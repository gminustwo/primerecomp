#include "MetroidPrime/HUD/CHudBallInterfaceMP1.hpp"

#include "GuiSys/CGuiCamera.hpp"
#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiGroup.hpp"
#include "GuiSys/CGuiModel.hpp"
#include "GuiSys/CGuiTextPane.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"

extern "C" int sprintf(char* buf, const char* format, ...);

CHudBallInterfaceMP1::CHudBallInterfaceMP1(CGuiFrame& frame, int powerBombs, int powerBombCapacity,
                                           int bombs, bool hasBombs, bool hasPowerBombs)
: mCamera(nullptr)
, mBombStuff(nullptr)
, mBombDeco(nullptr)
, mPowerBombIcon(nullptr)
, mPowerBombDigits(nullptr)
, mPivot(nullptr)
, mNonFunctional(nullptr)
, mCameraPos(0.0f, 0.0f, 0.0f)
, mPowerBombs(powerBombs)
, mPowerBombCapacity(powerBombCapacity)
, mBombs(bombs)
, mHasPowerBombs(hasPowerBombs) {
  mCamera = frame.GetFrameCamera();
  mBombStuff = frame.FindWidget("basewidget_bombstuff");
  mPowerBombDigits = static_cast< CGuiTextPane* >(frame.FindWidget("textpane_bombdigits"));
  mPowerBombIcon = static_cast< CGuiModel* >(frame.FindWidget("model_bombicon"));
  mBombDeco = frame.FindWidget("basewidget_bombdeco");
  mPivot = frame.FindWidget("basewidget_pivot");
  mNonFunctional = frame.FindWidget("basewidget_nonfunctional");
  for (int i = 0; i < kMaxBombs; ++i) {
    const rstl::string name(CBasics::Stringize("%s%d", "group_bombcount", i));
    const CGuiGroup* group = static_cast< CGuiGroup* >(frame.FindWidget(name));
    CGuiWidget* filled = group->GetWorkerWidget(1);
    CGuiWidget* empty = group->GetWorkerWidget(0);
    mBombsFilled.push_back(filled);
    mBombsEmpty.push_back(empty);
    if (filled != nullptr) {
      filled->SetColor(gpTweakGuiColors->GetBallBombFilledColor());
    }
    if (empty != nullptr) {
      empty->SetColor(gpTweakGuiColors->GetBallBombEmptyColor());
    }
  }
  mBombDeco->SetColor(gpTweakGuiColors->GetBallBombDecoColor());
  mCameraPos = mCamera->GetLocalPosition();
  CGuiWidget* energyDeco = frame.FindWidget("basewidget_energydeco");
  if (energyDeco != nullptr) {
    energyDeco->SetColor(gpTweakGuiColors->GetBallBombEnergyColor());
  }
  Set(mPowerBombs, powerBombCapacity, bombs, hasBombs, hasPowerBombs, true);
  ApplyHudOptions();
}

void CHudBallInterfaceMP1::Set(int powerBombs, int powerBombCapacity, int bombs, bool hasBombs,
                               bool hasPowerBombs, bool init) {
  if (mPowerBombs != powerBombs || init) {
    char digits[20];
    sprintf(digits, "%02d", powerBombs);
    mPowerBombDigits->TextSupport().SetText(CStringExtras::ConvertToU16String(digits), nullptr,
                                            false, CGuiTextSupport::EForceRefresh(0));
    mPowerBombs = powerBombs;
    UpdatePowerBombReadoutColors();
  }
  if (mPowerBombCapacity != powerBombCapacity || init) {
    mPowerBombCapacity = powerBombCapacity;
    UpdatePowerBombReadoutColors();
  }
  if (mHasPowerBombs != hasPowerBombs) {
    mHasPowerBombs = hasPowerBombs;
    UpdatePowerBombReadoutColors();
  }
  for (int i = 0; i < kMaxBombs; ++i) {
    mBombsFilled[i]->SetVisibility(i < bombs && hasBombs, NGuiUtils::kTM_Children);
    mBombsEmpty[i]->SetVisibility(i >= bombs && hasBombs, NGuiUtils::kTM_Children);
  }
  mBombs = bombs;
  const bool hasCapacity = mPowerBombCapacity > 0;
  mBombDeco->SetVisibility(hasCapacity && hasBombs, NGuiUtils::kTM_Children);
  mPowerBombDigits->SetVisibility(hasCapacity, NGuiUtils::kTM_Children);
  mPowerBombIcon->SetVisibility(hasCapacity, NGuiUtils::kTM_Children);
}

void CHudBallInterfaceMP1::ApplyHudOptions() {
  const CColor4f color(1.0f, 1.0f, 1.0f, gpGameState->GetGameOptions().GetHudAlphaF());
  mPivot->SetColor(color);
  mNonFunctional->SetColor(color);
}

void CHudBallInterfaceMP1::UpdatePowerBombReadoutColors() {
  const bool hasBombs = mPowerBombs > 0;
  const bool hasCapacity = mPowerBombCapacity > 0;
  const CColor4f clear(0.0f, 0.0f, 0.0f, 0.0f);
  mPowerBombDigits->TextSupport().SetFontColor(
      hasBombs      ? gpTweakGuiColors->GetPowerBombDigitAvailableFont()
      : hasCapacity ? gpTweakGuiColors->GetPowerBombDigitDelpetedFont()
                    : clear);
  mPowerBombDigits->TextSupport().SetOutlineColor(
      hasBombs      ? gpTweakGuiColors->GetPowerBombDigitAvailableOutline()
      : hasCapacity ? gpTweakGuiColors->GetPowerBombDigitDelpetedOutline()
                    : clear);
  mPowerBombIcon->SetColor(
      hasBombs && mHasPowerBombs ? gpTweakGuiColors->GetPowerBombIconAvailableColor()
      : hasCapacity              ? gpTweakGuiColors->GetPowerBombIconDepletedColor()
                                 : clear);
}

void CHudBallInterfaceMP1::SetBallModeFactor(float factor) {
  const float height =
      gpTweakGui->GetBallViewportYReduction() * float(COsContext::GetScreenHeight()) * 0.5f;
  const float offset = (height * factor - height) * 0.01f;
  mCamera->SetO2PTransform(CTransform4f::Translate(
      CVector3f(mCameraPos.GetX(), mCameraPos.GetY() + offset, mCameraPos.GetZ())));
}

void CHudBallInterfaceMP1::Update(float dt) {}

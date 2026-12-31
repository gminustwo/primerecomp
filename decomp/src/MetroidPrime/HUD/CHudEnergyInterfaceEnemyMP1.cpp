#include "MetroidPrime/HUD/CHudEnergyInterfaceEnemyMP1.hpp"

#include "GuiSys/CAuiEnergyBarT01.hpp"
#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiTextPane.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"

CHudEnergyInterfaceEnemyMP1::CHudEnergyInterfaceEnemyMP1(CGuiFrame& frame)
: mAlpha(1.0f)
, mFader(0.0f)
, mEnergy(0.0f)
, mMaxEnergy(0.0f)
, mVisible(false)
, mFollowsAlpha(true)
, mBaseWidget(nullptr)
, mEnergyBar(nullptr)
, mName(nullptr) {
  mBaseWidget = frame.FindWidget("basewidget_bossenergystuff");
  mEnergyBar = static_cast< CAuiEnergyBarT01* >(frame.FindWidget("energybart01_bossbar"));
  mName = static_cast< CGuiTextPane* >(frame.FindWidget("textpane_boss"));
  mEnergyBar->SetTesselation(0.2f);
  const CTweakGuiColorsMP1::SPerVisorColors& colors = gpTweakGuiColors->GetVisorColors(0);
  mEnergyBar->SetFillShadowEmptyColors(colors.mEnergyBarFilled, colors.mEnergyBarShadow,
                                       colors.mEnergyBarEmpty);
}

CHudEnergyInterfaceEnemyMP1::~CHudEnergyInterfaceEnemyMP1() {}

void CHudEnergyInterfaceEnemyMP1::SetEnemyEnergyBarParms(bool visible, float energy,
                                                         float maxEnergy,
                                                         const rstl::u16string& name,
                                                         bool followAlpha) {
  mVisible = visible;
  mFollowsAlpha = followAlpha;
  if (visible) {
    mEnergyBar->SetFilledDrainSpeed(1000.0f * (0.001f * maxEnergy));
    mEnergyBar->SetCurrEnergy(energy, CAuiEnergyBarT01::kLD_Normal);
    mEnergyBar->SetMaxEnergy(maxEnergy);
    mName->TextSupport().SetText(name, nullptr, false, CGuiTextSupport::EForceRefresh(0));
  }
  mEnergy = energy;
  mMaxEnergy = maxEnergy;
}

void CHudEnergyInterfaceEnemyMP1::SetAlpha(float alpha) {
  if (mFollowsAlpha) {
    mAlpha = alpha;
  }
}

void CHudEnergyInterfaceEnemyMP1::Update(float dt, float alpha) {
  if (mVisible) {
    mFader = CMath::NeonMin(mFader + dt, 1.0f);
  } else {
    mFader = CMath::NeonMax(mFader - dt, 0.0f);
  }
  if (mFader > 0.0f) {
    mBaseWidget->SetColor(CColor4f(1.0f, 1.0f, 1.0f, mFader * mAlpha * alpha));
    mBaseWidget->SetVisibility(true, NGuiUtils::kTM_Children);
  } else {
    mBaseWidget->SetVisibility(false, NGuiUtils::kTM_Children);
  }
}

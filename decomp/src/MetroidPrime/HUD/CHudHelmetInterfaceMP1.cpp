#include "MetroidPrime/HUD/CHudHelmetInterfaceMP1.hpp"

#include "GuiSys/CGuiCamera.hpp"
#include "GuiSys/CGuiFrame.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"

CHudHelmetInterfaceMP1::CHudHelmetInterfaceMP1(CGuiFrame& frame)
: mOrientation(CMatrix3f::skIdentity)
, mPivotPosition(0.0f, 0.0f, 0.0f)
, mOffset(0.0f, 0.0f, 0.0f)
, mHelmetVisibleDebug(true)
, mHelmetVisibleGame(true)
, mGlowVisibleDebug(true)
, mGlowVisibleGame(true)
, mMoved(false)
, mCamera(nullptr)
, mPivot(nullptr)
, mHelmet(nullptr)
, mGlow(nullptr)
, mHelmetLight(nullptr) {
  mCamera = frame.GetFrameCamera();
  mPivot = frame.FindWidget(rstl::string_l("basewidget_pivot"));
  mHelmet = frame.FindWidget(rstl::string_l("basewidget_helmet"));
  mGlow = frame.FindWidget(rstl::string_l("basewidget_glow"));
  mHelmetLight = frame.FindWidget(rstl::string_l("basewidget_helmetlight"));
  mPivotPosition = mPivot->GetIdleXform().GetTranslation();
  mHelmetLight->SetColor(gpTweakGuiColors->GetHelmetLightColor());
}

void CHudHelmetInterfaceMP1::SetIsVisibleDebug(bool helmet, bool glow) {
  mHelmetVisibleDebug = helmet;
  mGlowVisibleDebug = glow;
  UpdateVisibility();
}

void CHudHelmetInterfaceMP1::UpdateVisibility() {
  const bool on = gpGameState->GetGameOptions().GetIsHelmetOn();
  const bool helmet = on && mHelmetVisibleDebug && mHelmetVisibleGame;
  const bool glow = on && mGlowVisibleDebug && mGlowVisibleGame;
  mHelmet->SetVisibility(helmet, NGuiUtils::kTM_Children);
  mGlow->SetVisibility(glow, NGuiUtils::kTM_Children);
}

void CHudHelmetInterfaceMP1::SetIsVisibleGame(bool helmet, bool glow) {
  mHelmetVisibleGame = helmet;
  mGlowVisibleGame = glow;
  UpdateVisibility();
}

void CHudHelmetInterfaceMP1::ApplyHudOptions() {
  mPivot->SetVisibility(gpGameState->GetGameOptions().GetIsHelmetOn(), NGuiUtils::kTM_Children);
}

void CHudHelmetInterfaceMP1::SetCameraDebugOptions(float fov, float y, float z) {
  mCamera->SetFov(fov);
  mCamera->SetIdleXform(
      CTransform4f(mCamera->GetIdleXform().BuildMatrix3f(), CVector3f(0.0f, z, -y)));
}

void CHudHelmetInterfaceMP1::SetFlashMagnitude(float magnitude) {
  mHelmetLight->SetColor(CColor4f::Add(gpTweakGuiColors->GetHelmetLightColor(),
                                       CColor4f(magnitude, magnitude, magnitude, magnitude)));
}

void CHudHelmetInterfaceMP1::SetOrientation(const CMatrix3f& orientation) {
  mOrientation = orientation;
  mMoved = true;
}

void CHudHelmetInterfaceMP1::SetOffset(const CVector3f& offset) {
  mOffset = offset;
  mMoved = true;
}

void CHudHelmetInterfaceMP1::Update(float dt) {
  if (mMoved) {
    mMoved = false;
    mPivot->SetIdleXform(CTransform4f(mOrientation, mPivotPosition + mOffset));
  }
}

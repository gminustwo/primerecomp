#include "MetroidPrime/HUD/CHudFreeLookInterfaceXRayMP1.hpp"

#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiModel.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"
#include "libm.h"

CHudFreeLookInterfaceXRayMP1::CHudFreeLookInterfaceXRayMP1(CGuiFrame& frame, bool freeLook,
                                                           bool controlHeld, bool lockedOn)
: mFreeLookLeftPos(0.0f, 0.0f, 0.0f)
, mFreeLookRightPos(0.0f, 0.0f, 0.0f)
, mFreeLookInterp(0.0f)
, mInFreeLook(freeLook)
, mLookControlHeld(controlHeld)
, mIsVisibleDebug(true)
, mIsVisibleGame(true)
, mFreeLook(nullptr)
, mShield(nullptr)
, mFreeLookLeft(nullptr)
, mFreeLookRight(nullptr) {
  mFreeLook = frame.FindWidget("basewidget_freelook");
  mFreeLookLeft = static_cast< CGuiModel* >(frame.FindWidget("model_freelookleft"));
  mFreeLookRight = static_cast< CGuiModel* >(frame.FindWidget("model_freelookright"));
  mShield = static_cast< CGuiModel* >(frame.FindWidget("model_shield"));
  mFreeLookLeftPos = mFreeLookLeft->GetLocalPosition();
  mFreeLookRightPos = mFreeLookRight->GetLocalPosition();
  mShield->SetIsAlwaysDepthWrite(true);
}

void CHudFreeLookInterfaceXRayMP1::SetFreeLookState(bool freeLook, bool controlHeld, bool lockedOn,
                                                    float angle) {
  mInFreeLook = freeLook;
  mLookControlHeld = controlHeld;
  // The lines on it are that far apart, so no more of the angle shows.
  const float turn = fmodf(angle, 0.15822f);
  mFreeLookLeft->SetO2PTransform(
      CTransform4f(CMatrix3f::RotateZ(CRelAngle::FromRadians(-turn)), mFreeLookLeftPos));
  mFreeLookRight->SetO2PTransform(
      CTransform4f(CMatrix3f::RotateZ(CRelAngle::FromRadians(turn)), mFreeLookRightPos));
  const float alpha = mFreeLookInterp;
  mFreeLook->SetColor(CColor4f(1.0f, 1.0f, 1.0f, alpha));
  mFreeLook->SetVisibility(alpha != 0.0f, NGuiUtils::kTM_Children);
}

void CHudFreeLookInterfaceXRayMP1::SetIsVisibleDebug(bool visible) {
  mIsVisibleDebug = visible;
  UpdateVisibility();
}

void CHudFreeLookInterfaceXRayMP1::UpdateVisibility() {
  const bool visible = mIsVisibleDebug && mIsVisibleGame;
  mFreeLookLeft->SetVisibility(visible, NGuiUtils::kTM_Children);
  mFreeLookRight->SetVisibility(visible, NGuiUtils::kTM_Children);
  if (visible) {
    Update(0.0f);
  }
}

void CHudFreeLookInterfaceXRayMP1::SetIsVisibleGame(bool visible) {
  mIsVisibleGame = visible;
  UpdateVisibility();
}

void CHudFreeLookInterfaceXRayMP1::Update(float dt) {
  const float step = dt / gpTweakGui->GetFreeLookFadeTime();
  mFreeLookInterp = mInFreeLook ? CMath::NeonMin(mFreeLookInterp + step, 1.0f)
                                : CMath::NeonMax(mFreeLookInterp - step, 0.0f);
}

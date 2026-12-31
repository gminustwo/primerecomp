#include "MetroidPrime/HUD/CHudFreeLookInterfaceGenericMP1.hpp"

#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiModel.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"
#include "libm.h"

CHudFreeLookInterfaceGenericMP1::CHudFreeLookInterfaceGenericMP1(CGuiFrame& frame,
                                                                 NHudMP1::EHud hud, bool freeLook,
                                                                 bool controlHeld, bool lockedOn)
: mHud(hud)
, mFreeLookLeftXf(CTransform4f::skIdentity)
, mFreeLookRightXf(CTransform4f::skIdentity)
, mFreeLookInterp(0.0f)
, mLockOnInterp(lockedOn && hud == NHudMP1::kHT_Scan ? 0.0f : 1.0f)
, mInFreeLook(freeLook)
, mLookControlHeld(controlHeld)
, mLockedOnObj(lockedOn)
, mIsVisibleDebug(true)
, mIsVisibleGame(true)
, mLeft(nullptr)
, mShieldLeft(nullptr)
, mFreeLookLeft(nullptr)
, mRight(nullptr)
, mShieldRight(nullptr)
, mFreeLookRight(nullptr)
, mOutlines(nullptr) {
  mLeft = frame.FindWidget("basewidget_freelookleft");
  mShieldLeft = static_cast< CGuiModel* >(frame.FindWidget("model_shieldleft"));
  mFreeLookLeft = static_cast< CGuiModel* >(frame.FindWidget("model_freelookleft"));
  mRight = frame.FindWidget("basewidget_freelookright");
  mShieldRight = static_cast< CGuiModel* >(frame.FindWidget("model_shieldright"));
  mFreeLookRight = static_cast< CGuiModel* >(frame.FindWidget("model_freelookright"));
  mOutlines = frame.FindWidget("basewidget_outlinesb");
  mFreeLookLeftXf = mFreeLookLeft->GetIdleXform();
  mFreeLookRightXf = mFreeLookRight->GetIdleXform();
  mShieldLeft->SetIsAlwaysDepthWrite(true);
  mShieldRight->SetIsAlwaysDepthWrite(true);
}

void CHudFreeLookInterfaceGenericMP1::SetFreeLookState(bool freeLook, bool controlHeld,
                                                       bool lockedOn, float angle) {
  mInFreeLook = freeLook;
  mLookControlHeld = controlHeld;
  mLockedOnObj = lockedOn;
  // The lines on it are 1 apart, so no more of the way shows.
  const float offset = 8.0f * fmodf(angle, 0.125f);
  mFreeLookLeft->SetO2PTransform(mFreeLookLeftXf *
                                 CTransform4f::Translate(CVector3f(0.0f, offset, -0.0f)));
  mFreeLookRight->SetO2PTransform(mFreeLookRightXf *
                                  CTransform4f::Translate(CVector3f(0.0f, offset, -0.0f)));
  const float alpha = mFreeLookInterp * (1.0f - mLockOnInterp);
  mLeft->SetColor(CColor4f(1.0f, 1.0f, 1.0f, alpha));
  mRight->SetColor(CColor4f(1.0f, 1.0f, 1.0f, alpha));
  if (mOutlines != nullptr) {
    mOutlines->SetColor(CColor4f(1.0f, 1.0f, 1.0f, 0.7f * alpha + 0.3f));
  }
  mLeft->SetVisibility(alpha != 0.0f, NGuiUtils::kTM_Children);
  mRight->SetVisibility(alpha != 0.0f, NGuiUtils::kTM_Children);
}

void CHudFreeLookInterfaceGenericMP1::SetIsVisibleDebug(bool visible) {
  mIsVisibleDebug = visible;
  UpdateVisibility();
}

void CHudFreeLookInterfaceGenericMP1::UpdateVisibility() {
  const bool visible = mIsVisibleDebug && mIsVisibleGame;
  mLeft->SetVisibility(visible, NGuiUtils::kTM_Children);
  mRight->SetVisibility(visible, NGuiUtils::kTM_Children);
  if (visible) {
    Update(0.0f);
  }
}

void CHudFreeLookInterfaceGenericMP1::SetIsVisibleGame(bool visible) {
  mIsVisibleGame = visible;
  UpdateVisibility();
}

void CHudFreeLookInterfaceGenericMP1::Update(float dt) {
  const float step = dt / gpTweakGui->GetFreeLookFadeTime();
  mFreeLookInterp = mInFreeLook ? CMath::NeonMin(mFreeLookInterp + step, 1.0f)
                                : CMath::NeonMax(mFreeLookInterp - step, 0.0f);
  if (mLockedOnObj && mHud == NHudMP1::kHT_Scan) {
    mLockOnInterp = CMath::NeonMin(mLockOnInterp + 2.0f * dt, 1.0f);
  } else {
    mLockOnInterp = CMath::NeonMax(mLockOnInterp - 2.0f * dt, 0.0f);
  }
}

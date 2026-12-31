#include "MetroidPrime/Components/CCameraAdditiveFOVGOC.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "libm.h"

static const float kDegreesTolerance = 0.01f; // the name is a guess

// After the time given only a hundredth of the way is left.
static inline float GetBlendFactor(float dt, float time) {
  return time > 1.1920929e-7f ? 1.f - powf(1.f - 0.99f, dt / time) : 1.f;
}

static inline float Blend(float from, float to, float factor) { return from + (to - from) * factor; }

COMPONENT_CASTS_SOURCE(CCameraAdditiveFOVGOC, 0x8666855a)

CCameraAdditiveFOVGOC::~CCameraAdditiveFOVGOC() {}

COMPONENT_TYPE_SOURCE(CCameraAdditiveFOVGOC, 0x8666855a)

COMPONENT_INTERFACE_SOURCE(CCameraAdditiveFOVGOC, 0x8666855a)

CCameraAdditiveFOVGOC::CCameraAdditiveFOVGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mFOV(CRelAngle::FromRadians(0.f))
, mState(GetData().x18_ ? kS_BlendIn : kS_Disabled) {}

void CCameraAdditiveFOVGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
}

void CCameraAdditiveFOVGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x4cf4ed4:
    OnAction_Disable(mgr, msg);
    break;
  case 0x2e9a4f38:
    OnAction_Enable(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x8567bc1a:
    OnAction_Remove(mgr, msg);
    break;
  }
}

void CCameraAdditiveFOVGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CCameraAdditiveFOVGOC::OnAction_Enable(CStateManager& mgr, const CScriptMsg&) {
  if (!IsReallyActive()) {
    return;
  }
  if (mState == kS_Disabled || mState == kS_BlendOut) {
    mState = kS_BlendIn;
  } else if (mState == kS_Hold) {
    mHoldTime = GetData().x14_;
  }
  mgr.DisplayManager()->CameraManager()->AddAdditiveFOV(*this);
}

void CCameraAdditiveFOVGOC::OnAction_Disable(CStateManager&, const CScriptMsg&) {
  if (IsReallyActive() && (mState == kS_BlendIn || mState == kS_Hold)) {
    mState = kS_BlendOut;
  }
}

void CCameraAdditiveFOVGOC::OnAction_Remove(CStateManager&, const CScriptMsg&) {
  if (IsReallyActive()) {
    mFOV = CRelAngle::FromRadians(0.f);
    mState = kS_Disabled;
  }
}

NScriptMsg::EScriptAction CCameraAdditiveFOVGOC::GetEnableAction() {
  static const NScriptMsg::EScriptAction kEnable = {0x2e9a4f38};
  return kEnable;
}

void CCameraAdditiveFOVGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg&) {
  if (IsReallyActive() && mState != kS_Disabled) {
    mgr.DisplayManager()->CameraManager()->AddAdditiveFOV(*this);
  }
}

bool CCameraAdditiveFOVGOC::IsDisabled() const { return !IsReallyActive() || mState == kS_Disabled; }

void CCameraAdditiveFOVGOC::Update(float dt) {
  switch (mState) {
  case kS_BlendIn:
    mFOV = CRelAngle::FromDegrees(
        Blend(mFOV.AsDegrees(), GetData().mAdditiveFOV, GetBlendFactor(dt, GetData().xc_)));
    if (__builtin_fabsf(mFOV.AsDegrees() - GetData().mAdditiveFOV) < kDegreesTolerance) {
      mFOV = CRelAngle::FromDegrees(GetData().mAdditiveFOV);
      mState = kS_Hold;
      mHoldTime = GetData().x14_;
    }
    break;
  case kS_Hold:
    if (mHoldTime >= 0.f) {
      mHoldTime -= dt;
      if (mHoldTime < 0.f) {
        mState = kS_BlendOut;
      }
    }
    break;
  case kS_BlendOut:
    mFOV = CRelAngle::FromDegrees(Blend(mFOV.AsDegrees(), 0.f, GetBlendFactor(dt, GetData().x10_)));
    if (__builtin_fabsf(mFOV.AsDegrees()) < kDegreesTolerance) {
      mFOV = CRelAngle::FromRadians(0.f);
      mState = kS_Disabled;
    }
    break;
  }
}

COMPONENT_CONSTRUCT(CCameraAdditiveFOVGOC)
COMPONENT_SIZE(CCameraAdditiveFOVGOC)

#include "MetroidPrime/Components/CAutoExposureHintGOC.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAutoExposureHint.hpp"

COMPONENT_CASTS_SOURCE(CAutoExposureHintGOC, 0x98694074)

CAutoExposureHintGOC::CAutoExposureHintGOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mInsideFluid(false), mRequested(true), mExternallyDisabled(false) {}

COMPONENT_TYPE_SOURCE(CAutoExposureHintGOC, 0x98694074)

COMPONENT_INTERFACE_SOURCE(CAutoExposureHintGOC, 0x98694074)

void CAutoExposureHintGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x2a9477a0:
    OnAction_RequestOn(mgr, msg);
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xfcd50b95:
    OnAction_RequestOff(mgr, msg);
    break;
  }
}

CAutoExposureHintGOC::~CAutoExposureHintGOC() {}

int CAutoExposureHintGOC::GetPriority() const { return Properties< SLdrAutoExposureHint >().x8_; }

CAutoExposureHintGOC::SParams CAutoExposureHintGOC::GetParams() const {
  const SLdrAutoExposureHint& ldr = Properties< SLdrAutoExposureHint >();
  return SParams(ldr.xc_, ldr.x10_, ldr.x14_, (ldr.x14_ - ldr.x10_) * ldr.x18_ + ldr.x10_, ldr.x1c_);
}

bool CAutoExposureHintGOC::GetShouldDisplay() const {
  return IsReallyActive() && !mExternallyDisabled && mRequested;
}

void CAutoExposureHintGOC::UpdateRegistration(CStateManager& mgr, bool on,
                                              NPostFXManager::ETransitionType transition) {
  CPostFXManager* const effects = mgr.SceneManager()->PostFXManager();
  if (on) {
    effects->RegisterAutoExposureHintObject(*this, transition);
  } else {
    effects->UnregisterAutoExposureHintObject(*this);
  }
}

void CAutoExposureHintGOC::RequestOn(CStateManager& mgr) {
  if (IsReallyActive() && Properties< SLdrAutoExposureHint >().mAutoExposureFluidVisibilityEnum != kFV_Always) {
    mRequested = true;
    if (!mExternallyDisabled) {
      UpdateRegistration(mgr, true, NPostFXManager::kTT_Immediate);
    }
  }
}

void CAutoExposureHintGOC::RequestOff(CStateManager& mgr) {
  if (IsReallyActive() && Properties< SLdrAutoExposureHint >().mAutoExposureFluidVisibilityEnum != kFV_Always) {
    mRequested = false;
    if (!mExternallyDisabled) {
      UpdateRegistration(mgr, false, NPostFXManager::kTT_Immediate);
    }
  }
}

void CAutoExposureHintGOC::SetExternallyDisabled(CStateManager& mgr, bool disabled,
                                                 NPostFXManager::ETransitionType transition) {
  if (mExternallyDisabled != disabled) {
    mExternallyDisabled = disabled;
    UpdateRegistration(mgr, IsReallyActive() && !disabled && mRequested, transition);
  }
}

void CAutoExposureHintGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mRequested = Properties< SLdrAutoExposureHint >().mAutoExposureFluidVisibilityEnum == kFV_Always;
  if (!mExternallyDisabled) {
    UpdateRegistration(mgr, IsReallyActive() && mRequested, NPostFXManager::kTT_Immediate);
  }
  if (Properties< SLdrAutoExposureHint >().mAutoExposureFluidVisibilityEnum != kFV_Always) {
    InsideFluidStateChanged(mgr, mgr.GetDisplayManager()->GetCameraManager()->IsInsideFluid());
  }
}

void CAutoExposureHintGOC::InsideFluidStateChanged(CStateManager& mgr, const bool inside) {
  if (mInsideFluid == inside) {
    return;
  }
  mInsideFluid = inside;
  const bool requested = mRequested;
  switch (Properties< SLdrAutoExposureHint >().mAutoExposureFluidVisibilityEnum) {
  case kFV_InFluid:
    mRequested = inside;
    break;
  case kFV_OutOfFluid:
    mRequested = !inside;
    break;
  }
  if (requested != mRequested && !mExternallyDisabled) {
    UpdateRegistration(mgr, IsReallyActive() && mRequested, NPostFXManager::kTT_Gradual);
  }
}

void CAutoExposureHintGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  if (IsReallyActive() && Properties< SLdrAutoExposureHint >().mAutoExposureFluidVisibilityEnum != kFV_Always) {
    mInsideFluidSlot = mgr.DisplayManager()->CameraManager()->ConnectInsideFluidStateChangedCallback(
        TFunctorR< void, CStateManager&, const bool >(this, &CAutoExposureHintGOC::InsideFluidStateChanged));
  }
}

void CAutoExposureHintGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  UpdateRegistration(mgr, IsReallyActive() && !mExternallyDisabled && mRequested, NPostFXManager::kTT_Immediate);
  mInsideFluidSlot.reset();
  CAutoExposureHintGOC::ConnectAreaFunctorsInternal(mgr);
}

void CAutoExposureHintGOC::OnAction_RequestOn(CStateManager& mgr, const CScriptMsg& msg) { RequestOn(mgr); }

void CAutoExposureHintGOC::OnAction_RequestOff(CStateManager& mgr, const CScriptMsg& msg) { RequestOff(mgr); }

void CAutoExposureHintGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mgr.SceneManager()->PostFXManager()->UnregisterAutoExposureHintObject(*this);
  mInsideFluidSlot.reset();
}

COMPONENT_CONSTRUCT(CAutoExposureHintGOC)
COMPONENT_SIZE(CAutoExposureHintGOC)

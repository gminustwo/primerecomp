#include "MetroidPrime/Components/CPerformanceHintGOC.hpp"

#include "MetroidPrime/CPerformanceHintManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPerformanceHint.hpp"

COMPONENT_CASTS_SOURCE(CPerformanceHintGOC, 0x6f5a20be)

COMPONENT_TYPE_SOURCE(CPerformanceHintGOC, 0x6f5a20be)

COMPONENT_INTERFACE_SOURCE(CPerformanceHintGOC, 0x6f5a20be)

void CPerformanceHintGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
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
  }
}

CPerformanceHintGOC::CPerformanceHintGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mHint() {
  InitializeHint();
}

CPerformanceHintGOC::~CPerformanceHintGOC() {}

void CPerformanceHintGOC::InitializeHint() {
  const SLdrPerformanceHint& from = Properties< SLdrPerformanceHint >();
  NDynamicResolution::SDesc& desc = mHint.mDynamicResolution;
  switch (from.mDynamicResolutionMode) {
  case NDynamicResolution::kM_Off:
    desc.mMode = NDynamicResolution::kM_Off;
    break;
  case NDynamicResolution::kM_Explicit:
    desc.mMode = NDynamicResolution::kM_Explicit;
    desc.mExplicit.mScale = from.x10_;
    desc.mExplicit.mTransition = from.mDynamicResolutionTransition;
    break;
  case NDynamicResolution::kM_Monitor:
    desc.mMode = NDynamicResolution::kM_Monitor;
    desc.mMonitor.x0_ = from.xc_;
    desc.mMonitor.mScale = from.x10_;
    desc.mMonitor.x8_ = from.x14_;
    desc.mMonitor.xc_ = from.x1c_;
    desc.mMonitor.x10_ = from.x20_;
    break;
  default:
    break;
  }
  mHint.mPriority = from.x24_;
  desc.x20_ = from.x28_;
}

void CPerformanceHintGOC::AddToPerformanceHintManager(CStateManager& mgr) {
  mgr.GameData()->PerformanceHintManager().AddPerformanceHint(mHint);
}

void CPerformanceHintGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mgr.GameData()->PerformanceHintManager().RemovePerformanceHint(mHint);
}

void CPerformanceHintGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mHint.mDynamicResolution.mMode != NDynamicResolution::kM_Off) {
    AddToPerformanceHintManager(mgr);
  } else {
    mgr.GameData()->PerformanceHintManager().RemovePerformanceHint(mHint);
  }
}

void CPerformanceHintGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive() && mHint.mDynamicResolution.mMode != NDynamicResolution::kM_Off) {
    AddToPerformanceHintManager(mgr);
  }
}

COMPONENT_CONSTRUCT(CPerformanceHintGOC)
COMPONENT_SIZE(CPerformanceHintGOC)

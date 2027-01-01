#include "MetroidPrime/Components/CFSMHotSwapperGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/FSM/CFSMHotSwapInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFSMHotSwapper.hpp"

COMPONENT_CASTS_SOURCE(CFSMHotSwapperGOC, 0x2ce325)

CFSMHotSwapperGOC::CFSMHotSwapperGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CFSMHotSwapperGOC::~CFSMHotSwapperGOC() {}

void CFSMHotSwapperGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  for (const SLdrHotSwapFSM& swap : Properties< SLdrFSMHotSwapper >().mHotSwaps) {
    CFSMHotSwapInfo info(swap.mSubFlow, swap.mStateMachine, EntityGOC()->GetAreaAssetId());
    info.ForceHotSwapSubflow(mgr, *EntityGOC());
  }
}

COMPONENT_TYPE_SOURCE(CFSMHotSwapperGOC, 0x2ce325)

COMPONENT_INTERFACE_SOURCE(CFSMHotSwapperGOC, 0x2ce325)

void CFSMHotSwapperGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CFSMHotSwapperGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CFSMHotSwapperGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CFSMHotSwapperGOC)
COMPONENT_SIZE(CFSMHotSwapperGOC)

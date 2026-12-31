#include "MetroidPrime/Components/COcclusionGOC.hpp"

COMPONENT_CASTS_SOURCE(COcclusionGOC, 0xf6a30345)

COcclusionGOC::COcclusionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, x40_(-1) {}

COcclusionGOC::~COcclusionGOC() {}

COMPONENT_TYPE_SOURCE(COcclusionGOC, 0xf6a30345)

COMPONENT_INTERFACE_SOURCE(COcclusionGOC, 0xf6a30345)

void COcclusionGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
}

void COcclusionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void COcclusionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void COcclusionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

bool COcclusionGOC::IsVisible(const CStateManager& mgr) const {
  return true;
}

void COcclusionGOC::UpdateOcclusionQueryState(CStateManager& mgr, bool visible) {}

void COcclusionGOC::UpdateOcclusionQueryBounds(CStateManager& mgr, const CAABox& bounds) {}

NGeneration::EResetResult COcclusionGOC::ResetForGeneration(CStateManager& mgr,
                                                            const NGeneration::SGenerateOptions& options) {
  return NGeneration::kRR_Ready;
}

COMPONENT_CONSTRUCT(COcclusionGOC)
COMPONENT_SIZE(COcclusionGOC)

#include "MetroidPrime/Components/CAddActorEntityFlagGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"

COMPONENT_CASTS_SOURCE(CAddActorEntityFlagGOC, 0xd813a35a)

CAddActorEntityFlagGOC::CAddActorEntityFlagGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CAddActorEntityFlagGOC::~CAddActorEntityFlagGOC() {}

COMPONENT_TYPE_SOURCE(CAddActorEntityFlagGOC, 0xd813a35a)

COMPONENT_INTERFACE_SOURCE(CAddActorEntityFlagGOC, 0xd813a35a)

void CAddActorEntityFlagGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CAddActorEntityFlagGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CAddActorEntityFlagGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CAddActorEntityFlagGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  EntityGOC()->SetBit9();
}

NGeneration::EResetResult CAddActorEntityFlagGOC::ResetForGeneration(CStateManager& mgr,
                                                                     const NGeneration::SGenerateOptions& options) {
  return NGeneration::EResetResult(0);
}

COMPONENT_CONSTRUCT(CAddActorEntityFlagGOC)
COMPONENT_SIZE(CAddActorEntityFlagGOC)

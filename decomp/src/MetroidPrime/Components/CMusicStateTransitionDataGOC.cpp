#include "MetroidPrime/Components/CMusicStateTransitionDataGOC.hpp"

COMPONENT_CASTS_SOURCE(CMusicStateTransitionDataGOC, 0xa86001c4)

CMusicStateTransitionDataGOC::CMusicStateTransitionDataGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CMusicStateTransitionDataGOC::~CMusicStateTransitionDataGOC() {}

COMPONENT_TYPE_SOURCE(CMusicStateTransitionDataGOC, 0xa86001c4)

COMPONENT_INTERFACE_SOURCE(CMusicStateTransitionDataGOC, 0xa86001c4)

void CMusicStateTransitionDataGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CMusicStateTransitionDataGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CMusicStateTransitionDataGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CMusicStateTransitionDataGOC)
COMPONENT_SIZE(CMusicStateTransitionDataGOC)

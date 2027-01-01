#include "MetroidPrime/Components/CScriptedAnimationDataGOC.hpp"

COMPONENT_CASTS_SOURCE(CScriptedAnimationDataGOC, 0x80b94fcd)

CScriptedAnimationDataGOC::CScriptedAnimationDataGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CScriptedAnimationDataGOC::~CScriptedAnimationDataGOC() {}

COMPONENT_TYPE_SOURCE(CScriptedAnimationDataGOC, 0x80b94fcd)

COMPONENT_INTERFACE_SOURCE(CScriptedAnimationDataGOC, 0x80b94fcd)

void CScriptedAnimationDataGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CScriptedAnimationDataGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CScriptedAnimationDataGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CScriptedAnimationDataGOC)
COMPONENT_SIZE(CScriptedAnimationDataGOC)

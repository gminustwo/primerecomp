#include "MetroidPrime/Components/CScriptedJumpDataGOC.hpp"

COMPONENT_CASTS_SOURCE(CScriptedJumpDataGOC, 0x331613d1)

CScriptedJumpDataGOC::CScriptedJumpDataGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CScriptedJumpDataGOC::~CScriptedJumpDataGOC() {}

COMPONENT_TYPE_SOURCE(CScriptedJumpDataGOC, 0x331613d1)

COMPONENT_INTERFACE_SOURCE(CScriptedJumpDataGOC, 0x331613d1)

void CScriptedJumpDataGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CScriptedJumpDataGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CScriptedJumpDataGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CScriptedJumpDataGOC)
COMPONENT_SIZE(CScriptedJumpDataGOC)

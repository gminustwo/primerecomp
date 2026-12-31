// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#include "MetroidPrime/Components/CEndGameGOC.hpp"

COMPONENT_CASTS_SOURCE(CEndGameGOC, 0x18c0ad0f)

CEndGameGOC::CEndGameGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CEndGameGOC::~CEndGameGOC() {}

COMPONENT_TYPE_SOURCE(CEndGameGOC, 0x18c0ad0f)

COMPONENT_INTERFACE_SOURCE(CEndGameGOC, 0x18c0ad0f)

void CEndGameGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CEndGameGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CEndGameGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CEndGameGOC::OnAction_CompleteGame(CStateManager& mgr, const CScriptMsg& msg) {}

void CEndGameGOC::OnAction_EndGame(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CEndGameGOC)
COMPONENT_SIZE(CEndGameGOC)

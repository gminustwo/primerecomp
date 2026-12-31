#include "MetroidPrime/Components/CNavigationPathPointGOC.hpp"

static const NScriptMsg::EScriptEvent skSE_Pinged = {0xae0bceaf}; // the name is a guess

COMPONENT_CASTS_SOURCE(CNavigationPathPointGOC, 0xce69684b)

CNavigationPathPointGOC::CNavigationPathPointGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CNavigationPathPointGOC::~CNavigationPathPointGOC() {}

COMPONENT_TYPE_SOURCE(CNavigationPathPointGOC, 0xce69684b)

COMPONENT_INTERFACE_SOURCE(CNavigationPathPointGOC, 0xce69684b)

void CNavigationPathPointGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x141159b4:
    OnAction_Ping(mgr, msg);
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
  }
}

void CNavigationPathPointGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CNavigationPathPointGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CNavigationPathPointGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CNavigationPathPointGOC::OnAction_Ping(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    QueueScriptMsgs(skSE_Pinged, mgr);
  }
}

COMPONENT_CONSTRUCT(CNavigationPathPointGOC)
COMPONENT_SIZE(CNavigationPathPointGOC)

// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#include "MetroidPrime/Components/CActionControlPointGOC.hpp"

COMPONENT_CASTS_SOURCE(CActionControlPointGOC, 0xe795d2b1)

CActionControlPointGOC::CActionControlPointGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CActionControlPointGOC::~CActionControlPointGOC() {}

COMPONENT_TYPE_SOURCE(CActionControlPointGOC, 0xe795d2b1)

COMPONENT_INTERFACE_SOURCE(CActionControlPointGOC, 0xe795d2b1)

void CActionControlPointGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CActionControlPointGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CActionControlPointGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CActionControlPointGOC)
COMPONENT_SIZE(CActionControlPointGOC)

// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#include "MetroidPrime/Components/CNavigationPathPointOffMeshLinkGOC.hpp"

COMPONENT_CASTS_SOURCE(CNavigationPathPointOffMeshLinkGOC, 0x37b90174)

CNavigationPathPointOffMeshLinkGOC::CNavigationPathPointOffMeshLinkGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CNavigationPathPointOffMeshLinkGOC::~CNavigationPathPointOffMeshLinkGOC() {}

COMPONENT_TYPE_SOURCE(CNavigationPathPointOffMeshLinkGOC, 0x37b90174)

COMPONENT_INTERFACE_SOURCE(CNavigationPathPointOffMeshLinkGOC, 0x37b90174)

void CNavigationPathPointOffMeshLinkGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CNavigationPathPointOffMeshLinkGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CNavigationPathPointOffMeshLinkGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CNavigationPathPointOffMeshLinkGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CNavigationPathPointOffMeshLinkGOC)
COMPONENT_SIZE(CNavigationPathPointOffMeshLinkGOC)

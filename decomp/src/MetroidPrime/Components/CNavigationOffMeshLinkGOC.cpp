#include "MetroidPrime/Components/CNavigationOffMeshLinkGOC.hpp"

COMPONENT_CASTS_SOURCE(CNavigationOffMeshLinkGOC, 0x85298bea)

CNavigationOffMeshLinkGOC::CNavigationOffMeshLinkGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CNavigationOffMeshLinkGOC::~CNavigationOffMeshLinkGOC() {}

COMPONENT_TYPE_SOURCE(CNavigationOffMeshLinkGOC, 0x85298bea)

COMPONENT_INTERFACE_SOURCE(CNavigationOffMeshLinkGOC, 0x85298bea)

void CNavigationOffMeshLinkGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CNavigationOffMeshLinkGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CNavigationOffMeshLinkGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

// Remastered makes none of them.
CGameObjectComponent* LoadNavigationOffMeshLinkGOC(CStateManager& mgr, CInputStream& in, SGOComponentInfo& info) {
  return nullptr;
}

COMPONENT_CONSTRUCT(CNavigationOffMeshLinkGOC)
COMPONENT_SIZE(CNavigationOffMeshLinkGOC)

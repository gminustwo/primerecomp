// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#include "MetroidPrime/Components/CNavigationMeshIncludeExcludeHintGOC.hpp"

COMPONENT_CASTS_SOURCE(CNavigationMeshIncludeExcludeHintGOC, 0x20c7601e)

CNavigationMeshIncludeExcludeHintGOC::CNavigationMeshIncludeExcludeHintGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CNavigationMeshIncludeExcludeHintGOC::~CNavigationMeshIncludeExcludeHintGOC() {}

COMPONENT_TYPE_SOURCE(CNavigationMeshIncludeExcludeHintGOC, 0x20c7601e)

COMPONENT_INTERFACE_SOURCE(CNavigationMeshIncludeExcludeHintGOC, 0x20c7601e)

void CNavigationMeshIncludeExcludeHintGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CNavigationMeshIncludeExcludeHintGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CNavigationMeshIncludeExcludeHintGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CNavigationMeshIncludeExcludeHintGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CNavigationMeshIncludeExcludeHintGOC)
COMPONENT_SIZE(CNavigationMeshIncludeExcludeHintGOC)

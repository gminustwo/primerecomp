#include "MetroidPrime/Components/CAdapterManagerGOC.hpp"

COMPONENT_CASTS_SOURCE(CAdapterManagerGOC, 0x5cf17bfe)

COMPONENT_TYPE_SOURCE(CAdapterManagerGOC, 0x5cf17bfe)

COMPONENT_INTERFACE_SOURCE(CAdapterManagerGOC, 0x5cf17bfe)

void CAdapterManagerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CAdapterManagerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CAdapterManagerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CAdapterManagerGOC::CAdapterManagerGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CAdapterManagerGOC::~CAdapterManagerGOC() {}

COMPONENT_CONSTRUCT(CAdapterManagerGOC)
COMPONENT_SIZE(CAdapterManagerGOC)

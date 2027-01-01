#include "MetroidPrime/Components/CFactionManagerGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"

COMPONENT_CASTS_SOURCE(CFactionManagerGOC, 0x3bbbe401)

CFactionManagerGOC::CFactionManagerGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CFactionManagerGOC::~CFactionManagerGOC() {}

COMPONENT_TYPE_SOURCE(CFactionManagerGOC, 0x3bbbe401)

COMPONENT_INTERFACE_SOURCE(CFactionManagerGOC, 0x3bbbe401)

void CFactionManagerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CFactionManagerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  SetFactionManagerId(mgr);
}

void CFactionManagerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  SetFactionManagerId(mgr);
}

void CFactionManagerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  ClearFactionManagerId(mgr);
}

void CFactionManagerGOC::SetFactionManagerId(CStateManager& mgr) const {
  if (IsReallyActive()) {
    mgr.GameData()->SetFactionManagerId(GetUniqueId());
  } else {
    ClearFactionManagerId(mgr);
  }
}

void CFactionManagerGOC::ClearFactionManagerId(CStateManager& mgr) const {
  mgr.GameData()->RemoveFactionManagerId(mgr, GetUniqueId());
}

COMPONENT_CONSTRUCT(CFactionManagerGOC)
COMPONENT_SIZE(CFactionManagerGOC)

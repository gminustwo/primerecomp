#include "MetroidPrime/Components/CAiTargetManagerGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"

COMPONENT_CASTS_SOURCE(CAiTargetManagerGOC, 0x88e7782)

CAiTargetManagerGOC::CAiTargetManagerGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CAiTargetManagerGOC::~CAiTargetManagerGOC() {}

COMPONENT_TYPE_SOURCE(CAiTargetManagerGOC, 0x88e7782)

COMPONENT_INTERFACE_SOURCE(CAiTargetManagerGOC, 0x88e7782)

void CAiTargetManagerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CAiTargetManagerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  SetAiTargetManagerId(mgr);
}

void CAiTargetManagerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  SetAiTargetManagerId(mgr);
}

void CAiTargetManagerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  ClearAiTargetManagerId(mgr);
}

void CAiTargetManagerGOC::SetAiTargetManagerId(CStateManager& mgr) const {
  if (IsReallyActive()) {
    mgr.GameData()->SetAiTargetManagerId(GetUniqueId());
  } else {
    ClearAiTargetManagerId(mgr);
  }
}

void CAiTargetManagerGOC::ClearAiTargetManagerId(CStateManager& mgr) const {
  mgr.GameData()->RemoveAiTargetManagerId(mgr, GetUniqueId());
}

COMPONENT_CONSTRUCT(CAiTargetManagerGOC)
COMPONENT_SIZE(CAiTargetManagerGOC)

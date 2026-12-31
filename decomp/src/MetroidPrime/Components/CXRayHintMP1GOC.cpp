#include "MetroidPrime/Components/CXRayHintMP1GOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CXRayHintManager.hpp"

static const NScriptMsg::EScriptEvent kActive = {0xa79bcfd5}; // the names are guesses
static const NScriptMsg::EScriptEvent kInactive = {0x86432c69};
static const NScriptMsg::EScriptEvent kAdded = {0xd7afbb03};
static const NScriptMsg::EScriptEvent kRemoved = {0x2e1ddf9f};

COMPONENT_CASTS_SOURCE(CXRayHintMP1GOC, 0x98eea4ca)

CXRayHintMP1GOC::CXRayHintMP1GOC(SGOComponentInfo& info) : IGameHintGOC(info) {}

COMPONENT_TYPE_SOURCE(CXRayHintMP1GOC, 0x98eea4ca)

void CXRayHintMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x25477b63:
    OnAction_Remove(mgr, msg);
    break;
  case 0x3904194d:
    OnAction_OnRequest(mgr, msg);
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
  case 0x51aadc23:
    OnAction_OffRequest(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x9037b683:
    OnAction_QueryHintState(mgr, msg);
    break;
  }
}

HINT_COMPONENT_SOURCE(CXRayHintMP1GOC, *GameLogicMP1(mgr).GetXRayHintManager(), AddHintRequest, RemoveHintRequest, ReallyRemoveHint, GetCurrentHintId)

void CXRayHintMP1GOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (GetData().x24_ && IsReallyActive()) {
    (*GameLogicMP1(mgr).GetXRayHintManager()).AddHintRequest(mgr, *this, GetUniqueId());
  }
}

void CXRayHintMP1GOC::AddHint(CStateManager& mgr, TUniqueId sender) {
  GameLogicMP1(mgr).GetXRayHintManager()->AddHintRequest(mgr, *this, sender);
}

void CXRayHintMP1GOC::RemoveHint(CStateManager& mgr, TUniqueId sender) {
  GameLogicMP1(mgr).GetXRayHintManager()->ReallyRemoveHint(mgr, *this, sender);
}

COMPONENT_CONSTRUCT(CXRayHintMP1GOC)
COMPONENT_SIZE(CXRayHintMP1GOC)

#include "MetroidPrime/Components/CBacklightGOC.hpp"

#include "MetroidPrime/CPostFXManager.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"

static const NScriptMsg::EScriptEvent kActive = {0xda40fe97}; // the names are guesses
static const NScriptMsg::EScriptEvent kInactive = {0x789fc722};
static const NScriptMsg::EScriptEvent kAdded = {0x178de7b5};
static const NScriptMsg::EScriptEvent kRemoved = {0xf7db8b3c};

COMPONENT_CASTS_SOURCE(CBacklightGOC, 0x190d20d7)

CBacklightGOC::CBacklightGOC(SGOComponentInfo& info) : IGameHintGOC(info) {}

COMPONENT_TYPE_SOURCE(CBacklightGOC, 0x190d20d7)

void CBacklightGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x108201a1:
    OnAction_OnRequest(mgr, msg);
    break;
  case 0x26e1b6f7:
    OnAction_Remove(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x471243ff:
    OnAction_OffRequest(mgr, msg);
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
  case 0xb28d9c6e:
    OnAction_QueryHintState(mgr, msg);
    break;
  }
}

HINT_COMPONENT_SOURCE(CBacklightGOC, mgr.SceneManager()->PostFXManager()->BacklightManager(), AddHintRequest, RemoveHintRequest, ReallyRemoveHint, GetCurrentHintId)

void CBacklightGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (GetData().x1c_ && IsReallyActive()) {
    (mgr.SceneManager()->PostFXManager()->BacklightManager()).AddHintRequest(mgr, *this, GetUniqueId());
  }
}

void CBacklightGOC::AddHint(CStateManager& mgr, TUniqueId source) {
  mgr.SceneManager()->PostFXManager()->BacklightManager().AddHintRequest(mgr, *this, source);
}

void CBacklightGOC::RemoveHint(CStateManager& mgr, TUniqueId source) {
  mgr.SceneManager()->PostFXManager()->BacklightManager().RemoveHintRequest(mgr, *this, source);
}

COMPONENT_CONSTRUCT(CBacklightGOC)
COMPONENT_SIZE(CBacklightGOC)

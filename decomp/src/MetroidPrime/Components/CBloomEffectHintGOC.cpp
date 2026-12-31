#include "MetroidPrime/Components/CBloomEffectHintGOC.hpp"

#include "MetroidPrime/CPostFXManager.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"

static const NScriptMsg::EScriptEvent kActive = {0x9f91354f}; // the names are guesses
static const NScriptMsg::EScriptEvent kInactive = {0x02595c16};
static const NScriptMsg::EScriptEvent kAdded = {0x724363c2};
static const NScriptMsg::EScriptEvent kRemoved = {0xefde2350};

COMPONENT_CASTS_SOURCE(CBloomEffectHintGOC, 0xf66b9100)

CBloomEffectHintGOC::CBloomEffectHintGOC(SGOComponentInfo& info) : IGameHintGOC(info) {}

COMPONENT_TYPE_SOURCE(CBloomEffectHintGOC, 0xf66b9100)

void CBloomEffectHintGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x3a7b2343:
    OnAction_OffRequest(mgr, msg);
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x9e76851b:
    OnAction_Remove(mgr, msg);
    break;
  case 0xb3079e3a:
    OnAction_OnRequest(mgr, msg);
    break;
  case 0xc5cf856f:
    OnAction_QueryHintState(mgr, msg);
    break;
  }
}

HINT_COMPONENT_SOURCE(CBloomEffectHintGOC, mgr.SceneManager()->PostFXManager()->BloomEffectManager(), AddHintRequest, RemoveHintRequest, ReallyRemoveHint, GetCurrentHintId)

void CBloomEffectHintGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (GetData().x30_ && IsReallyActive()) {
    (mgr.SceneManager()->PostFXManager()->BloomEffectManager()).AddHintRequest(mgr, *this, GetUniqueId());
  }
}

void CBloomEffectHintGOC::AddHint(CStateManager& mgr, TUniqueId source) {
  mgr.SceneManager()->PostFXManager()->BloomEffectManager().AddHintRequest(mgr, *this, source);
}

void CBloomEffectHintGOC::RemoveHint(CStateManager& mgr, TUniqueId source) {
  mgr.SceneManager()->PostFXManager()->BloomEffectManager().ReallyRemoveHint(mgr, *this, source);
}

COMPONENT_CONSTRUCT(CBloomEffectHintGOC)
COMPONENT_SIZE(CBloomEffectHintGOC)

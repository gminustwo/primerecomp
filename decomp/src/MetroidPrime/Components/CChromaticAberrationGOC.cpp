#include "MetroidPrime/Components/CChromaticAberrationGOC.hpp"

#include "Kyoto/Math/CMayaSpline.hpp"
#include "MetroidPrime/CChromaticAberrationManager.hpp"
#include "MetroidPrime/CPostFXManager.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"

static const NScriptMsg::EScriptEvent kActive = {0x77e22c54}; // the names are guesses
static const NScriptMsg::EScriptEvent kInactive = {0x2ca4d448};
static const NScriptMsg::EScriptEvent kAdded = {0xde581eef};
static const NScriptMsg::EScriptEvent kRemoved = {0x8e56300b};

COMPONENT_CASTS_SOURCE(CChromaticAberrationGOC, 0x2b854b47)

CChromaticAberrationGOC::CChromaticAberrationGOC(SGOComponentInfo& info)
: IGameHintGOC(info) {}

COMPONENT_TYPE_SOURCE(CChromaticAberrationGOC, 0x2b854b47)

void CChromaticAberrationGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x67181ff8:
    OnAction_Remove(mgr, msg);
    break;
  case 0x8fd42a56:
    OnAction_QueryHintState(mgr, msg);
    break;
  case 0xb33d08ec:
    OnAction_OffRequest(mgr, msg);
    break;
  case 0xfd592ddf:
    OnAction_OnRequest(mgr, msg);
    break;
  }
}

HINT_COMPONENT_SOURCE(CChromaticAberrationGOC, mgr.SceneManager()->PostFXManager()->ChromaticAberrationManager(),
                      AddHintRequest, RemoveHintRequest, ReallyRemoveHint, GetCurrentHintId)

void CChromaticAberrationGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (GetData().x60_ && IsReallyActive()) {
    (mgr.SceneManager()->PostFXManager()->ChromaticAberrationManager()).AddHintRequest(mgr, *this, GetUniqueId());
  }
}

void CChromaticAberrationGOC::AddHint(CStateManager& mgr, TUniqueId sender) {
  mgr.SceneManager()->PostFXManager()->ChromaticAberrationManager().AddHintRequest(mgr, *this, sender);
}

void CChromaticAberrationGOC::RemoveHint(CStateManager& mgr, TUniqueId sender) {
  mgr.SceneManager()->PostFXManager()->ChromaticAberrationManager().ReallyRemoveHint(mgr, *this, sender);
}

float CChromaticAberrationGOC::GetIntensity(float time) const {
  return GetData().x62_ ? GetData().mSpline.EvaluateAt(time, nullptr) : GetData().x48_;
}

COMPONENT_CONSTRUCT(CChromaticAberrationGOC)
COMPONENT_SIZE(CChromaticAberrationGOC)

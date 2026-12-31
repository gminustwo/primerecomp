#include "MetroidPrime/Components/CColorGradeHintGOC.hpp"

#include "MetroidPrime/CColorGradeManager.hpp"
#include "MetroidPrime/CPostFXManager.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"

static const NScriptMsg::EScriptEvent kActive = {0x3c6cbfcd}; // the names are guesses
static const NScriptMsg::EScriptEvent kInactive = {0x24f31723};
static const NScriptMsg::EScriptEvent kAdded = {0x157c2063};
static const NScriptMsg::EScriptEvent kRemoved = {0x38f629ce};

COMPONENT_CASTS_SOURCE(CColorGradeHintGOC, 0xa36cd908)

CColorGradeHintGOC::CColorGradeHintGOC(SGOComponentInfo& info)
: IGameHintGOC(info) {}

COMPONENT_TYPE_SOURCE(CColorGradeHintGOC, 0xa36cd908)

void CColorGradeHintGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x25592fa2:
    OnAction_OnRequest(mgr, msg);
    break;
  case 0x332214ff:
    OnAction_OffRequest(mgr, msg);
    break;
  case 0x3580a822:
    OnAction_Remove(mgr, msg);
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
  case 0xc72bd43d:
    OnAction_QueryHintState(mgr, msg);
    break;
  }
}

HINT_COMPONENT_SOURCE(CColorGradeHintGOC, mgr.SceneManager()->PostFXManager()->ColorGradeManager(), AddHintRequest,
                      RemoveHintRequest, ReallyRemoveHint, GetCurrentHintId)

void CColorGradeHintGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (GetData().x14_ && IsReallyActive()) {
    (mgr.SceneManager()->PostFXManager()->ColorGradeManager()).AddHintRequest(mgr, *this, GetUniqueId());
  }
}

void CColorGradeHintGOC::AddHint(CStateManager& mgr, TUniqueId sender) {
  mgr.SceneManager()->PostFXManager()->ColorGradeManager().AddHintRequest(mgr, *this, sender);
}

void CColorGradeHintGOC::RemoveHint(CStateManager& mgr, TUniqueId sender) {
  mgr.SceneManager()->PostFXManager()->ColorGradeManager().ReallyRemoveHint(mgr, *this, sender);
}

COMPONENT_CONSTRUCT(CColorGradeHintGOC)
COMPONENT_SIZE(CColorGradeHintGOC)

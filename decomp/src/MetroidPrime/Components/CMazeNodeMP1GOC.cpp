#include "MetroidPrime/Components/CMazeNodeMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMazeNodeMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CMazeNodeMP1GOC, 0x47e5d68b)

CMazeNodeMP1GOC::CMazeNodeMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CMazeNodeMP1GOC::~CMazeNodeMP1GOC() {}

COMPONENT_TYPE_SOURCE(CMazeNodeMP1GOC, 0x47e5d68b)

void CMazeNodeMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x2bb04b03:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0x3b4906ad:
    OnAction_Activate_Legacy(mgr, msg);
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
  case 0x94dd987f:
    OnAction_SetToZero(mgr, msg);
    break;
  case 0xa9971d6f:
    OnAction_Action(mgr, msg);
    break;
  case 0xd2b157b9:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CMazeNodeMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x3b4906ad};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xd2b157b9};
  case kSM_SetToZero:
    return NScriptMsg::EScriptAction{0x94dd987f};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x2bb04b03};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0xa9971d6f};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CMazeNodeMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x2bb04b03:
    return kSM_ToggleActive;
  case 0x3b4906ad:
    return kSM_Activate;
  case 0x94dd987f:
    return kSM_SetToZero;
  case 0xa9971d6f:
    return kSM_Action;
  case 0xd2b157b9:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CMazeNodeMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x4b17a948};
  case kSS_Closed:
    return NScriptMsg::EScriptEvent{0xaef057e1};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x840bbed6};
  case kSS_MaxReached:
    return NScriptMsg::EScriptEvent{0x45a441eb};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0x452055f0};
  case kSS_DeactivateState:
    return NScriptMsg::EScriptEvent{0x1bc4af88};
  case kSS_Modify:
    return NScriptMsg::EScriptEvent{0x6462b3d3};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CMazeNodeMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x1bc4af88:
    return kSS_DeactivateState;
  case 0x452055f0:
    return kSS_Zero;
  case 0x45a441eb:
    return kSS_MaxReached;
  case 0x4b17a948:
    return kSS_Active;
  case 0x6462b3d3:
    return kSS_Modify;
  case 0x840bbed6:
    return kSS_Inactive;
  case 0xaef057e1:
    return kSS_Closed;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CMazeNodeMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Closed:
  case kSS_Inactive:
  case kSS_MaxReached:
  case kSS_Zero:
  case kSS_DeactivateState:
  case kSS_Modify:
    return true;
  default:
    return false;
  }
}

void CMazeNodeMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMazeNodeMP1GOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMazeNodeMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CMazeNodeMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMazeNodeMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMazeNodeMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMazeNodeMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrMazeNodeMP1& from = Properties< SLdrMazeNodeMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_MazeNode), EntityGOC()->Placement().mTransform, from.mCol, from.mRow,
                  CScriptMazeNodeMP1::EUpOrRight(from.mSide),
                  NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(from.mActorPos),
                  NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(from.mTriggerPos),
                  NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(from.mEffectPos), from.x38_);
}

COMPONENT_CONSTRUCT(CMazeNodeMP1GOC)
COMPONENT_SIZE(CMazeNodeMP1GOC)

#include "MetroidPrime/Components/CARepulsorMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrARepulsorMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CARepulsorMP1GOC, 0x85e5e721)

CARepulsorMP1GOC::CARepulsorMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CARepulsorMP1GOC::~CARepulsorMP1GOC() {}

COMPONENT_TYPE_SOURCE(CARepulsorMP1GOC, 0x85e5e721)

void CARepulsorMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x40285987:
    OnAction_ToggleActive(mgr, msg);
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
  case 0x604ee124:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xa80abbff:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CARepulsorMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x604ee124};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xa80abbff};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x40285987};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CARepulsorMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x40285987:
    return kSM_ToggleActive;
  case 0x604ee124:
    return kSM_Activate;
  case 0xa80abbff:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CARepulsorMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xa514ce83};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xd62d07ff};
  case kSS_Modify:
    return NScriptMsg::EScriptEvent{0xdd9179bc};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CARepulsorMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0xa514ce83:
    return kSS_Active;
  case 0xd62d07ff:
    return kSS_Inactive;
  case 0xdd9179bc:
    return kSS_Modify;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CARepulsorMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Modify:
    return true;
  default:
    return false;
  }
}

void CARepulsorMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CARepulsorMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CARepulsorMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CARepulsorMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CARepulsorMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity.emplace(CEntityInfoMP1(this, kST_Repulsor), EntityGOC()->Placement().mTranslation,
                  Properties< SLdrARepulsorMP1 >().mRadius);
}

COMPONENT_CONSTRUCT(CARepulsorMP1GOC)
COMPONENT_SIZE(CARepulsorMP1GOC)

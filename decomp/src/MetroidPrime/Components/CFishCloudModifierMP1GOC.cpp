#include "MetroidPrime/Components/CFishCloudModifierMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFishCloudModifierMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CFishCloudModifierMP1GOC, 0x41bc06dd)

CFishCloudModifierMP1GOC::CFishCloudModifierMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CFishCloudModifierMP1GOC::~CFishCloudModifierMP1GOC() {}

COMPONENT_TYPE_SOURCE(CFishCloudModifierMP1GOC, 0x41bc06dd)

void CFishCloudModifierMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x40464b43:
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
  case 0xb46d92dc:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xbcd0198c:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CFishCloudModifierMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xb46d92dc};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xbcd0198c};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x40464b43};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CFishCloudModifierMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x40464b43:
    return kSM_ToggleActive;
  case 0xb46d92dc:
    return kSM_Activate;
  case 0xbcd0198c:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CFishCloudModifierMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xa84d0d55};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xdd780aff};
  case kSS_Modify:
    return NScriptMsg::EScriptEvent{0x36dc568d};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CFishCloudModifierMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x36dc568d:
    return kSS_Modify;
  case 0xa84d0d55:
    return kSS_Active;
  case 0xdd780aff:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CFishCloudModifierMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Modify:
    return true;
  default:
    return false;
  }
}

void CFishCloudModifierMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFishCloudModifierMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFishCloudModifierMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFishCloudModifierMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CFishCloudModifierMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrFishCloudModifierMP1& properties = Properties< SLdrFishCloudModifierMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_FishCloudModifier), EntityGOC()->Placement().mTranslation,
                  properties.mIsRepulsor, properties.mSwirl, properties.mRadius, properties.mPriority);
}

COMPONENT_CONSTRUCT(CFishCloudModifierMP1GOC)
COMPONENT_SIZE(CFishCloudModifierMP1GOC)

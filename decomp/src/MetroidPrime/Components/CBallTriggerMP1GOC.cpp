#include "MetroidPrime/Components/CBallTriggerMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBallTriggerMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CBallTriggerMP1GOC, 0x50f2f67a)

CBallTriggerMP1GOC::CBallTriggerMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CBallTriggerMP1GOC::~CBallTriggerMP1GOC() {}

COMPONENT_TYPE_SOURCE(CBallTriggerMP1GOC, 0x50f2f67a)

void CBallTriggerMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x865e008:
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
  case 0x92585ab0:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xc43d3979:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CBallTriggerMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xc43d3979};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x92585ab0};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x865e008};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CBallTriggerMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x865e008:
    return kSM_ToggleActive;
  case 0x92585ab0:
    return kSM_Deactivate;
  case 0xc43d3979:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CBallTriggerMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x26e5ec3b};
  case kSS_Entered:
    return NScriptMsg::EScriptEvent{0x71066b41};
  case kSS_Exited:
    return NScriptMsg::EScriptEvent{0x237ae78f};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x32e32dc};
  case kSS_Inside:
    return NScriptMsg::EScriptEvent{0xc5b7f9b0};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CBallTriggerMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x32e32dc:
    return kSS_Inactive;
  case 0x237ae78f:
    return kSS_Exited;
  case 0x26e5ec3b:
    return kSS_Active;
  case 0x71066b41:
    return kSS_Entered;
  case 0xc5b7f9b0:
    return kSS_Inside;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CBallTriggerMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Entered:
  case kSS_Exited:
  case kSS_Inactive:
  case kSS_Inside:
    return true;
  default:
    return false;
  }
}

void CBallTriggerMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CBallTriggerMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CBallTriggerMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CBallTriggerMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CBallTriggerMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const NGame::SObjectInfo& placement = EntityGOC()->Placement();
  const CVector3f forceAngle =
      NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(Properties< SLdrBallTriggerMP1 >().mForceAngle);
  const SLdrBallTriggerMP1& properties = Properties< SLdrBallTriggerMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_BallTrigger), placement.mTranslation, placement.mScale, properties.mForce,
                  properties.mMinAngle, properties.mMaxDistance, forceAngle, properties.mStopPlayer, properties.x21_);
}

COMPONENT_CONSTRUCT(CBallTriggerMP1GOC)
COMPONENT_SIZE(CBallTriggerMP1GOC)

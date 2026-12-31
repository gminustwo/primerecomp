#include "MetroidPrime/Components/CShadowProjectorMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrShadowProjectorMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CShadowProjectorMP1GOC, 0x17db2246)

CShadowProjectorMP1GOC::CShadowProjectorMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CShadowProjectorMP1GOC, 0x17db2246)

void CShadowProjectorMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x265d8:
    OnAction_Decrement(mgr, msg);
    break;
  case 0x30c0c940:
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
  case 0x919167d5:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xe0351d82:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CShadowProjectorMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x30c0c940};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x919167d5};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0x265d8};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xe0351d82};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CShadowProjectorMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x265d8:
    return kSM_Decrement;
  case 0x30c0c940:
    return kSM_Activate;
  case 0x919167d5:
    return kSM_Deactivate;
  case 0xe0351d82:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CShadowProjectorMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x82ce3d7a};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x4f5f1dae};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0x600cfb3a};
  case kSS_Play:
    return NScriptMsg::EScriptEvent{0x64866083};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CShadowProjectorMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x4f5f1dae:
    return kSS_Inactive;
  case 0x600cfb3a:
    return kSS_Zero;
  case 0x64866083:
    return kSS_Play;
  case 0x82ce3d7a:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CShadowProjectorMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Zero:
  case kSS_Play:
    return true;
  default:
    return false;
  }
}

void CShadowProjectorMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CShadowProjectorMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CShadowProjectorMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CShadowProjectorMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CShadowProjectorMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CShadowProjectorMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrShadowProjectorMP1& properties = Properties< SLdrShadowProjectorMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_ShadowProjector), EntityGOC()->Placement().mTransform, properties.mScale,
                  NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.mOffset),
                  properties.mZOffsetAdjust, properties.mOpacity, properties.mOpacityRecip, properties.mPersistent,
                  properties.mTextureSize);
}

COMPONENT_CONSTRUCT(CShadowProjectorMP1GOC)
COMPONENT_SIZE(CShadowProjectorMP1GOC)

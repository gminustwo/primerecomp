#include "MetroidPrime/Components/CSteamMP1GOC.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/NScriptLoaderUtils.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSteamMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CSteamMP1GOC, 0xfc64463e)

CSteamMP1GOC::CSteamMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CSteamMP1GOC::~CSteamMP1GOC() {}

COMPONENT_TYPE_SOURCE(CSteamMP1GOC, 0xfc64463e)

void CSteamMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x8408489b:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xa0592e57:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xa7d8ffbf:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

void CSteamMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CSteamMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xa7d8ffbf};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x8408489b};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xa0592e57};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CSteamMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x8408489b:
    return kSM_Deactivate;
  case 0xa0592e57:
    return kSM_ToggleActive;
  case 0xa7d8ffbf:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CSteamMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xea3ee231};
  case kSS_Entered:
    return NScriptMsg::EScriptEvent{0xf83e1766};
  case kSS_Exited:
    return NScriptMsg::EScriptEvent{0x580f975f};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xd83c719f};
  case kSS_Inside:
    return NScriptMsg::EScriptEvent{0x67c5ff62};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CSteamMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x580f975f:
    return kSS_Exited;
  case 0x67c5ff62:
    return kSS_Inside;
  case 0xd83c719f:
    return kSS_Inactive;
  case 0xea3ee231:
    return kSS_Active;
  case 0xf83e1766:
    return kSS_Entered;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CSteamMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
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

void CSteamMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSteamMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSteamMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CSteamMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSteamMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrSteamMP1& properties = Properties< SLdrSteamMP1 >();
  const CVector3f scale = NScriptLoaderUtils::GetAreaTransformedScale(*info.mArea, EntityGOC()->Placement().mScale);
  const CAABox box(scale * -0.5f, scale * 0.5f);
  const CDamageInfoMP1 damage =
      NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mTrigger.mContactDamage);
  const CVector3f force = NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.mTrigger.mVector);
  mEntity.emplace(CEntityInfoMP1(this, kST_Steam), EntityGOC()->Placement().mTranslation, box, damage, force,
                  properties.mTrigger.mFlags, properties.x40_, properties.x50_, properties.x60_, properties.xe8_,
                  properties.xe0_, NScriptMsg::EScriptLink{0x2ae68d05}, properties.xd0_, properties.xf4_,
                  properties.xf8_, properties.xfc_, properties.x100_, properties.x98_, properties.xec_,
                  properties.xf0_, properties.xe4_, properties.x105_, properties.x104_);
}

COMPONENT_CONSTRUCT(CSteamMP1GOC)
COMPONENT_SIZE(CSteamMP1GOC)

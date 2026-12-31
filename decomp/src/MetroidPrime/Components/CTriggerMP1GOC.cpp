#include "MetroidPrime/Components/CTriggerMP1GOC.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/NScriptLoaderUtils.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTriggerMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CTriggerMP1GOC, 0xf526fc2a)

CTriggerMP1GOC::CTriggerMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CTriggerMP1GOC::~CTriggerMP1GOC() {}

COMPONENT_TYPE_SOURCE(CTriggerMP1GOC, 0xf526fc2a)

void CTriggerMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x3067f115:
    OnAction_Deactivate_Legacy(mgr, msg);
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
  case 0xb5dd4543:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xda363167:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xec222177:
    OnAction_Follow(mgr, msg);
    break;
  }
}

void CTriggerMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CTriggerMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xb5dd4543};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x3067f115};
  case kSM_Follow:
    return NScriptMsg::EScriptAction{0xec222177};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xda363167};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CTriggerMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x3067f115:
    return kSM_Deactivate;
  case 0xb5dd4543:
    return kSM_Activate;
  case 0xda363167:
    return kSM_ToggleActive;
  case 0xec222177:
    return kSM_Follow;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CTriggerMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x67e395e0};
  case kSS_Entered:
    return NScriptMsg::EScriptEvent{0xcba5a77b};
  case kSS_Exited:
    return NScriptMsg::EScriptEvent{0x8e8dd42d};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x731969d6};
  case kSS_Inside:
    return NScriptMsg::EScriptEvent{0xa380f53a};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CTriggerMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x67e395e0:
    return kSS_Active;
  case 0x731969d6:
    return kSS_Inactive;
  case 0x8e8dd42d:
    return kSS_Exited;
  case 0xa380f53a:
    return kSS_Inside;
  case 0xcba5a77b:
    return kSS_Entered;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CTriggerMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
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

void CTriggerMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CTriggerMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CTriggerMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CTriggerMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CTriggerMP1GOC::OnAction_Follow(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CTriggerMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrTriggerMP1& properties = Properties< SLdrTriggerMP1 >();
  const CVector3f scale = NScriptLoaderUtils::GetAreaTransformedScale(*EntityGOC()->GetArea(), EntityGOC()->Placement().mScale);
  const CAABox box(scale * -0.5f, scale * 0.5f);
  const CDamageInfoMP1 damage = NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mContactDamage);
  const CVector3f force = info.mArea->GetTransform().Rotate(
      NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.mForceField));
  mEntity.emplace(CEntityInfoMP1(this, kST_Trigger), EntityGOC()->Placement().mTranslation, box, damage, force,
                  properties.mTriggerFlags, properties.mDeactivateOnEntered, properties.mDeactivateOnExited,
                  properties.x44_, properties.x45_);
}

const CScriptTriggerMP1* CTriggerMP1GOC::GetScriptTriggerMP1() const {
  return mEntity.valid() ? &*mEntity : nullptr;
}

COMPONENT_CONSTRUCT(CTriggerMP1GOC)
COMPONENT_SIZE(CTriggerMP1GOC)

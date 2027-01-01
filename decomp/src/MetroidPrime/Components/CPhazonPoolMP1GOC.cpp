#include "MetroidPrime/Components/CPhazonPoolMP1GOC.hpp"

#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPhazonPoolMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CPhazonPoolMP1GOC, 0xacc3ce1e)

CPhazonPoolMP1GOC::CPhazonPoolMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CPhazonPoolMP1GOC, 0xacc3ce1e)

void CPhazonPoolMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xa0efdc5:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0x114ee26e:
    OnAction_Open(mgr, msg);
    break;
  case 0x28c2ed5b:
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
  case 0x4cf79556:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x894b7bca:
    OnAction_Close(mgr, msg);
    break;
  case 0xe4ae0008:
    OnAction_Decrement(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CPhazonPoolMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x4cf79556};
  case kSM_Close:
    return NScriptMsg::EScriptAction{0x894b7bca};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x28c2ed5b};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0xe4ae0008};
  case kSM_Open:
    return NScriptMsg::EScriptAction{0x114ee26e};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xa0efdc5};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CPhazonPoolMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0xa0efdc5:
    return kSM_ToggleActive;
  case 0x114ee26e:
    return kSM_Open;
  case 0x28c2ed5b:
    return kSM_Deactivate;
  case 0x4cf79556:
    return kSM_Activate;
  case 0x894b7bca:
    return kSM_Close;
  case 0xe4ae0008:
    return kSM_Decrement;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CPhazonPoolMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x330e2b04};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x1e8314e7};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CPhazonPoolMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x1e8314e7:
    return kSS_Inactive;
  case 0x330e2b04:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CPhazonPoolMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CPhazonPoolMP1GOC::OnAction_Open(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPhazonPoolMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPhazonPoolMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPhazonPoolMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPhazonPoolMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPhazonPoolMP1GOC::OnAction_Close(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPhazonPoolMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

CPhazonPoolMP1GOC::~CPhazonPoolMP1GOC() {}

void CPhazonPoolMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrPhazonPoolMP1& from = Properties< SLdrPhazonPoolMP1 >();
  mEntity.emplace(mgr, CEntityInfoMP1(this, kST_PhazonPool), EntityGOC()->Placement().mTransform,
                  EntityGOC()->Placement().mScale, from.x8_, from.x18_, from.x28_, from.x38_,
                  CScriptPhazonPoolMP1::EPhazonType(from.x7c_),
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(from.mContactDamage),
                  NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(from.mOrientedForce), from.mTriggerFlags,
                  from.x84_, from.x88_, from.x8c_, from.x94_, from.x90_);
}

COMPONENT_CONSTRUCT(CPhazonPoolMP1GOC)
COMPONENT_SIZE(CPhazonPoolMP1GOC)

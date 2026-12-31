#include "MetroidPrime/Components/CRadialDamageMP1GOC.hpp"

#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRadialDamageMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CRadialDamageMP1GOC, 0x93c5b36d)

CRadialDamageMP1GOC::CRadialDamageMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CRadialDamageMP1GOC::~CRadialDamageMP1GOC() {}

COMPONENT_TYPE_SOURCE(CRadialDamageMP1GOC, 0x93c5b36d)

void CRadialDamageMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x2cd12d0d:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0x33bed385:
    OnAction_Action(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x47a32961:
    OnAction_Activate_Legacy(mgr, msg);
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
  case 0xb063a138:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CRadialDamageMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x47a32961};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xb063a138};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x2cd12d0d};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0x33bed385};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CRadialDamageMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                         bool b) const {
  switch (action.mValue) {
  case 0x2cd12d0d:
    return kSM_ToggleActive;
  case 0x33bed385:
    return kSM_Action;
  case 0x47a32961:
    return kSM_Activate;
  case 0xb063a138:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CRadialDamageMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x78632a52};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xeacbd916};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CRadialDamageMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x78632a52:
    return kSS_Active;
  case 0xeacbd916:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CRadialDamageMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CRadialDamageMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRadialDamageMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CRadialDamageMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRadialDamageMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRadialDamageMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRadialDamageMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  static const CColor4f skBlack(0.f, 0.f, 0.f, 1.f);
  const CDamageInfoMP1 damage =
      NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(Properties< SLdrRadialDamageMP1 >().mContactDamage);
  const float radius = Properties< SLdrRadialDamageMP1 >().mRadius;
  mEntity.emplace(
      CEntityInfoMP1(this, kST_RadialDamage), CTransform4f::Translate(EntityGOC()->Placement().mTranslation),
      CScriptSpecialFunctionMP1::ESpecialFunction(0x2f), rstl::string_l(""), radius, 0.f, 0.f, 0.f,
      CVector3f::skZeroVector, skBlack, damage, CObjectId::Invalid(), CGuid::skInvalidGuidBase,
      CPlayerStateMP1::kIT_Invalid, CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(), kInvalidUniqueId);
}

COMPONENT_CONSTRUCT(CRadialDamageMP1GOC)
COMPONENT_SIZE(CRadialDamageMP1GOC)

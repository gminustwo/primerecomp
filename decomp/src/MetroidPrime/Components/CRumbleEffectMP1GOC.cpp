#include "MetroidPrime/Components/CRumbleEffectMP1GOC.hpp"

#include "Kyoto/CGuid.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRumbleEffectMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"
#include "rstl/string.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_RumbleOneShot = {0x1134fee0};
static const NScriptMsg::EScriptEvent skSE_RumbleOneShotAtOriginator = {0x8941304a};

COMPONENT_CASTS_SOURCE(CRumbleEffectMP1GOC, 0xa7c1e08d)

CRumbleEffectMP1GOC::CRumbleEffectMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CRumbleEffectMP1GOC::~CRumbleEffectMP1GOC() {}

COMPONENT_TYPE_SOURCE(CRumbleEffectMP1GOC, 0xa7c1e08d)

void CRumbleEffectMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x7e47fe44:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xa1f1fcf6:
    OnAction_Action(mgr, msg);
    break;
  case 0xa96a0d6c:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xc3663b4f:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

void CRumbleEffectMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CRumbleEffectMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x7e47fe44};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xa96a0d6c};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xc3663b4f};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0xa1f1fcf6};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CRumbleEffectMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                         bool b) const {
  switch (action.mValue) {
  case 0x7e47fe44:
    return kSM_Activate;
  case 0xa1f1fcf6:
    return kSM_Action;
  case 0xa96a0d6c:
    return kSM_Deactivate;
  case 0xc3663b4f:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CRumbleEffectMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xb4dbc351};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xbe6ce5b5};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CRumbleEffectMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0xb4dbc351:
    return kSS_Active;
  case 0xbe6ce5b5:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CRumbleEffectMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CRumbleEffectMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRumbleEffectMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRumbleEffectMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRumbleEffectMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRumbleEffectMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

static const CColor4f skBlack(0.f, 0.f, 0.f, 1.f);

void CRumbleEffectMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrRumbleEffectMP1& properties = Properties< SLdrRumbleEffectMP1 >();
  uint flags = properties.mFlags.x1_;
  if (properties.mFlags.x2_) {
    flags |= 2;
  }
  mEntity.emplace(CEntityInfoMP1(this, kST_RumbleEffect), EntityGOC()->Placement().mTransform,
                  CScriptSpecialFunctionMP1::ESpecialFunction(0x31), rstl::string_l(""), properties.xc_,
                  float(properties.x10_), float(flags), 0.f, CVector3f::skZeroVector, skBlack,
                  CDamageInfoMP1(CWeaponModeMP1(), 0.f, 0.f, 0.f, CObjectId::Invalid(), 1.f, CDataEnumValue(), false),
                  CObjectId::Invalid(), CGuid::skInvalidGuidBase, CPlayerStateMP1::EItemType(-1), CObjectId::Invalid(),
                  CObjectId::Invalid(), CObjectId::Invalid(), GetUniqueId());
}

void CRumbleEffectMP1GOC::StartRumbleOneShot(CStateManager& mgr, const CDataEnumValue& effect) {
  const rstl::rc_ptr< SLdrDataEnumValueActionPayload > payload = NewPayload< SLdrDataEnumValueActionPayload >();
  payload->mValue = effect;
  QueueScriptMsgs(skSE_RumbleOneShot, mgr, AsPayload(payload));
}

void CRumbleEffectMP1GOC::StartRumbleOneShotAtOriginator(CStateManager& mgr, const CDataEnumValue& effect,
                                                         const NScriptMsg::SOriginator& originator) {
  const rstl::rc_ptr< SLdrDataEnumValueActionPayload > payload = NewPayload< SLdrDataEnumValueActionPayload >();
  payload->mValue = effect;
  QueueScriptMsgs(skSE_RumbleOneShotAtOriginator, mgr, originator, AsPayload(payload));
}

COMPONENT_CONSTRUCT(CRumbleEffectMP1GOC)
COMPONENT_SIZE(CRumbleEffectMP1GOC)

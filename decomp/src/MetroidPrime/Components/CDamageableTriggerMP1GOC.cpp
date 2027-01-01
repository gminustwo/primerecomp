#include "MetroidPrime/Components/CDamageableTriggerMP1GOC.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/NScriptLoaderUtils.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageableTriggerMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

static const NScriptMsg::EScriptEvent skSE_Damage = {0xac050e55}; // the name is a guess

COMPONENT_CASTS_SOURCE(CDamageableTriggerMP1GOC, 0xdcb49607)

CDamageableTriggerMP1GOC::CDamageableTriggerMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CDamageableTriggerMP1GOC::~CDamageableTriggerMP1GOC() {}

COMPONENT_TYPE_SOURCE(CDamageableTriggerMP1GOC, 0xdcb49607)

void CDamageableTriggerMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1008d7fc:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x37645b8c:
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
  case 0x9a44ee6b:
    OnAction_Increment(mgr, msg);
    break;
  case 0xa17f93ea:
    OnAction_Decrement(mgr, msg);
    break;
  case 0xaa6fbfd8:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CDamageableTriggerMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x37645b8c};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x1008d7fc};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0xa17f93ea};
  case kSM_Increment:
    return NScriptMsg::EScriptAction{0x9a44ee6b};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xaa6fbfd8};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CDamageableTriggerMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x1008d7fc:
    return kSM_Deactivate;
  case 0x37645b8c:
    return kSM_Activate;
  case 0x9a44ee6b:
    return kSM_Increment;
  case 0xa17f93ea:
    return kSM_Decrement;
  case 0xaa6fbfd8:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CDamageableTriggerMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xaa329d2d};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xea713673};
  case kSS_MaxReached:
    return NScriptMsg::EScriptEvent{0xa8b512bb};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0x1f601653};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0xc8447a8};
  case kSS_Damage:
    return NScriptMsg::EScriptEvent{0x991107c};
  case kSS_InvulnDamage:
    return NScriptMsg::EScriptEvent{0x49d7160};
  case kSS_ReflectedDamage:
    return NScriptMsg::EScriptEvent{0xa0958e};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CDamageableTriggerMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0xa0958e:
    return kSS_ReflectedDamage;
  case 0x49d7160:
    return kSS_InvulnDamage;
  case 0x991107c:
    return kSS_Damage;
  case 0xc8447a8:
    return kSS_Dead;
  case 0x1f601653:
    return kSS_Zero;
  case 0xa8b512bb:
    return kSS_MaxReached;
  case 0xaa329d2d:
    return kSS_Active;
  case 0xea713673:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CDamageableTriggerMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_MaxReached:
  case kSS_Zero:
  case kSS_Dead:
  case kSS_Damage:
  case kSS_InvulnDamage:
  case kSS_ReflectedDamage:
    return true;
  default:
    return false;
  }
}

void CDamageableTriggerMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CDamageableTriggerMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDamageableTriggerMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDamageableTriggerMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDamageableTriggerMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDamageableTriggerMP1GOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_CONSTRUCT(CDamageableTriggerMP1GOC)
COMPONENT_SIZE(CDamageableTriggerMP1GOC)

// Which side of the box a direction points to. The name is the GameCube port's.
[[gnu::always_inline]] static inline uint ClassifyVector(const CVector3f& dir) {
  const CVector3f absDir(__builtin_fabsf(dir.GetX()), __builtin_fabsf(dir.GetY()), __builtin_fabsf(dir.GetZ()));
  int largest = 0;
  int second = 1;
  if (absDir[0] < absDir[1]) {
    largest = 1;
    second = 0;
  }
  if (absDir[second] < absDir[2]) {
    second = 2;
  }
  if (absDir[largest] < absDir[second]) {
    largest = second;
  }
  const bool negative = absDir[largest] != dir[largest];
  switch (largest) {
  case 0:
    return negative ? 8 : 4;
  case 1:
    return negative ? 0x20 : 0x10;
  case 2:
    return negative ? 2 : 1;
  default:
    return 0;
  }
}

[[gnu::always_inline]] static inline uint TransformDamageableTriggerFlags(const CGameArea& area, uint flags) {
  const CTransform4f rotation = area.GetTransform().GetRotation();
  uint result = 0;
  if (flags & 1) {
    result |= ClassifyVector(rotation * CVector3f::skForwardVector);
  }
  if (flags & 2) {
    result |= ClassifyVector(rotation * CVector3f::skBackVector);
  }
  if (flags & 4) {
    result |= ClassifyVector(rotation * CVector3f::skLeftVector);
  }
  if (flags & 8) {
    result |= ClassifyVector(rotation * CVector3f::skRightVector);
  }
  if (flags & 0x10) {
    result |= ClassifyVector(rotation * CVector3f::skUpVector);
  }
  if (flags & 0x20) {
    result |= ClassifyVector(rotation * CVector3f::skDownVector);
  }
  return result;
}

void CDamageableTriggerMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CHealthInfoMP1 health =
      NTypedefToMP1Type::SLdrHealthToHealthInfoMP1(Properties< SLdrDamageableTriggerMP1 >().mHealth);
  const CDamageVulnerabilityMP1 vulnerability =
      NTypedefToMP1Type::SLdrVulnerabilityToVulnerabilityMP1(Properties< SLdrDamageableTriggerMP1 >().mVulnerability);
  const CVisorParametersMP1 visor = NTypedefToMP1Type::SLdrVisor_MP1TypedefToVisorParametersMP1(
      Properties< SLdrDamageableTriggerMP1 >().mVisor);
  const uint faceFlag =
      TransformDamageableTriggerFlags(*EntityGOC()->GetArea(), Properties< SLdrDamageableTriggerMP1 >().x94_);
  mEntity.emplace(CEntityInfoMP1(this, kST_DamageableTrigger), EntityGOC()->Placement().mTranslation,
                  NScriptLoaderUtils::GetAreaTransformedScale(*EntityGOC()->GetArea(), EntityGOC()->Placement().mScale),
                  health, vulnerability, faceFlag,
                  Properties< SLdrDamageableTriggerMP1 >().mCanOrbit ? CScriptDamageableTriggerMP1::kCO_Orbit
                                                                    : CScriptDamageableTriggerMP1::kCO_NoOrbit,
                  visor, Properties< SLdrDamageableTriggerMP1 >().x9a_);
}

void CDamageableTriggerMP1GOC::NotifyDamageEvent(CStateManager& mgr, const TUniqueId& id, const CVector3f& position) {
  QueueScriptMsgs(skSE_Damage, mgr, NScriptMsg::SOriginator(id, CTransform4f::Translate(position)));
}

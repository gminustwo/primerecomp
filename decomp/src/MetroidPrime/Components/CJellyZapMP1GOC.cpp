#include "MetroidPrime/Components/CJellyZapMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrJellyZapMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CJellyZapMP1GOC, 0xfe939195)

CJellyZapMP1GOC::CJellyZapMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CJellyZapMP1GOC, 0xfe939195)

void CJellyZapMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x68913ec7:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xeea738cc:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xf62ebfd4:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CJellyZapMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xeea738cc};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x68913ec7};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xf62ebfd4};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CJellyZapMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x68913ec7:
    return kSM_Deactivate;
  case 0xeea738cc:
    return kSM_Activate;
  case 0xf62ebfd4:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CJellyZapMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x328f940f};
  case kSS_Arrived:
    return NScriptMsg::EScriptEvent{0xd3f5e8f6};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x2f764579};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x6592ab9a};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0xebaf0d15};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x13d1e0bc};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0x767c4feb};
  case kSS_Damage:
    return NScriptMsg::EScriptEvent{0x477ce0e1};
  case kSS_Modify:
    return NScriptMsg::EScriptEvent{0x38d5f3f9};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CJellyZapMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x13d1e0bc:
    return kSS_DeathRattle;
  case 0x2f764579:
    return kSS_Inactive;
  case 0x328f940f:
    return kSS_Active;
  case 0x38d5f3f9:
    return kSS_Modify;
  case 0x477ce0e1:
    return kSS_Damage;
  case 0x6592ab9a:
    return kSS_Dead;
  case 0x767c4feb:
    return kSS_AboutToMassivelyDie;
  case 0xd3f5e8f6:
    return kSS_Arrived;
  case 0xebaf0d15:
    return kSS_MassiveDeath;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CJellyZapMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Arrived:
  case kSS_Inactive:
  case kSS_Dead:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
  case kSS_Damage:
  case kSS_Modify:
    return true;
  default:
    return false;
  }
}

void CJellyZapMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CJellyZapMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CJellyZapMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CJellyZapMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CJellyZapMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CAnimationParametersMP1 animation = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(
      Properties< SLdrJellyZapMP1 >().mPatterned.mAnimSet);
  const CActorParametersMP1 actor = NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(
      Properties< SLdrJellyZapMP1 >().mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  const CEntityInfoMP1 entityInfo(this, kST_JellyZap);
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  const CDamageInfoMP1 damage =
      NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(Properties< SLdrJellyZapMP1 >().mAttackDamage);
  const SLdrJellyZapMP1& properties = Properties< SLdrJellyZapMP1 >();
  mEntity.emplace(entityInfo, xf, model, damage, properties.mAttackRadius, properties.x32c_, properties.x330_,
                  properties.x334_, properties.mAttackDelay, properties.x33c_, properties.x340_, properties.x344_,
                  properties.mPriority, properties.mRepulseRadius, properties.mAttractRadius, properties.x354_,
                  properties.x358_,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned), actor);
}

COMPONENT_SIZE(CJellyZapMP1GOC)

CGameObjectComponent* LoadJellyZapMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrJellyZapMP1& from = static_cast< const SLdrJellyZapMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CJellyZapMP1GOC >(in, info);
}

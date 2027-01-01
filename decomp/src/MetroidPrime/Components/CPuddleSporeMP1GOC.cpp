#include "MetroidPrime/Components/CPuddleSporeMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPuddleSporeMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CPuddleSporeMP1GOC, 0x242c3c90)

CPuddleSporeMP1GOC::CPuddleSporeMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CPuddleSporeMP1GOC::~CPuddleSporeMP1GOC() {}

COMPONENT_TYPE_SOURCE(CPuddleSporeMP1GOC, 0x242c3c90)

void CPuddleSporeMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xb498c9ba:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xe2e76a25:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xe4e421a8:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CPuddleSporeMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xb498c9ba};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xe4e421a8};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xe2e76a25};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CPuddleSporeMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                        bool b) const {
  switch (action.mValue) {
  case 0xb498c9ba:
    return kSM_Activate;
  case 0xe2e76a25:
    return kSM_ToggleActive;
  case 0xe4e421a8:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CPuddleSporeMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x65f5f161};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x250fcaee};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0x74c91592};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0xe8099374};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0x6409b8bc};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CPuddleSporeMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x250fcaee:
    return kSS_Inactive;
  case 0x6409b8bc:
    return kSS_AboutToMassivelyDie;
  case 0x65f5f161:
    return kSS_Active;
  case 0x74c91592:
    return kSS_Attack;
  case 0xe8099374:
    return kSS_DeathRattle;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CPuddleSporeMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Attack:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
    return true;
  default:
    return false;
  }
}

void CPuddleSporeMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CPuddleSporeMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPuddleSporeMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPuddleSporeMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CPuddleSporeMP1GOC)

CGameObjectComponent* LoadPuddleSporeMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrPuddleSporeMP1& from = static_cast< const SLdrPuddleSporeMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CPuddleSporeMP1GOC >(in, info);
}

void CPuddleSporeMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrPuddleSporeMP1& properties = Properties< SLdrPuddleSporeMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(mgr, static_cast< CPatternedMP1::EFlavorType >(properties.mFlavor),
                  CEntityInfoMP1(this, kST_PuddleSpore), EntityGOC()->Placement().mTransform, model,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned),
                  static_cast< CPatternedMP1::EColliderType >(properties.x364_), properties.mGlowFx,
                  properties.mGlowDuration, properties.mAttackDelay, properties.mTurnDelay, properties.x358_,
                  properties.mKnockPlayerImpulse, actor, properties.mWeapon,
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mProjectileDamage), properties.x360_);
}

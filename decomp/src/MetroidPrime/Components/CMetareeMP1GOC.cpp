#include "MetroidPrime/Components/CMetareeMP1GOC.hpp"

#include "Kyoto/IFactory.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMetareeMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CMetareeMP1GOC, 0x1230fa75)

CMetareeMP1GOC::CMetareeMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CMetareeMP1GOC::~CMetareeMP1GOC() {}

COMPONENT_TYPE_SOURCE(CMetareeMP1GOC, 0x1230fa75)

void CMetareeMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x2f6ca345:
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
  case 0x677f38fb:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x75038d99:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xcfc764bb:
    OnAction_Start(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CMetareeMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x677f38fb};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x75038d99};
  case kSM_Start:
    return NScriptMsg::EScriptAction{0xcfc764bb};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x2f6ca345};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CMetareeMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x2f6ca345:
    return kSM_ToggleActive;
  case 0x677f38fb:
    return kSM_Activate;
  case 0x75038d99:
    return kSM_Deactivate;
  case 0xcfc764bb:
    return kSM_Start;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CMetareeMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xb2919915};
  case kSS_Arrived:
    return NScriptMsg::EScriptEvent{0xe38ac339};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x23ad3405};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x90955660};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x76888a2c};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0xbf54dbab};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0x64fd58d3};
  case kSS_Damage:
    return NScriptMsg::EScriptEvent{0x2b3c525b};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CMetareeMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x23ad3405:
    return kSS_Inactive;
  case 0x2b3c525b:
    return kSS_Damage;
  case 0x64fd58d3:
    return kSS_AboutToMassivelyDie;
  case 0x76888a2c:
    return kSS_MassiveDeath;
  case 0x90955660:
    return kSS_Dead;
  case 0xb2919915:
    return kSS_Active;
  case 0xbf54dbab:
    return kSS_DeathRattle;
  case 0xe38ac339:
    return kSS_Arrived;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CMetareeMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Arrived:
  case kSS_Inactive:
  case kSS_Dead:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
  case kSS_Damage:
    return true;
  default:
    return false;
  }
}

void CMetareeMP1GOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetareeMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CMetareeMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetareeMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetareeMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CMetareeMP1GOC)

CGameObjectComponent* LoadMetareeMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrMetareeMP1& from = static_cast< const SLdrMetareeMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (gpResourceFactory->GetTypeById(patterned.GetAnimationParameters().GetACSFile()) != 'CHPR') {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CMetareeMP1GOC >(in, info);
}

void CMetareeMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrMetareeMP1& properties = Properties< SLdrMetareeMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(CEntityInfoMP1(this, kST_Metaree), CPatternedMP1::kFT_Zero, EntityGOC()->Placement().mTransform,
                  model, NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned),
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mContactDamage),
                  properties.mDropHeight, NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.mOffset),
                  properties.mAttackSpeed, CBodyStateInfoMP1::kBT_Invalid, properties.mDelay, properties.mHaltDelay,
                  actor);
}

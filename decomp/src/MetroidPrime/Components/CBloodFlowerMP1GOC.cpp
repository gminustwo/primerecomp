#include "MetroidPrime/Components/CBloodFlowerMP1GOC.hpp"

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
#include "MetroidPrime/ScriptLoader/SLdrBloodFlowerMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CBloodFlowerMP1GOC, 0x4deb1e3a)

CBloodFlowerMP1GOC::CBloodFlowerMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CBloodFlowerMP1GOC, 0x4deb1e3a)

void CBloodFlowerMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x81ff7bd7:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xd67bceae:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xe9bbab9a:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CBloodFlowerMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xd67bceae};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x81ff7bd7};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xe9bbab9a};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CBloodFlowerMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x81ff7bd7:
    return kSM_Deactivate;
  case 0xd67bceae:
    return kSM_Activate;
  case 0xe9bbab9a:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CBloodFlowerMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xc108dee0};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x1dc16b91};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0xecd4bbb9};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0xc78119ea};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0xb5244fad};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0xd8efe0c};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x7a78619a};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0xa84742d8};
  case kSS_Damage:
    return NScriptMsg::EScriptEvent{0x13c83538};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CBloodFlowerMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0xd8efe0c:
    return kSS_MassiveDeath;
  case 0x13c83538:
    return kSS_Damage;
  case 0x1dc16b91:
    return kSS_Inactive;
  case 0x7a78619a:
    return kSS_DeathRattle;
  case 0xa84742d8:
    return kSS_AboutToMassivelyDie;
  case 0xb5244fad:
    return kSS_Dead;
  case 0xc108dee0:
    return kSS_Active;
  case 0xc78119ea:
    return kSS_Attack;
  case 0xecd4bbb9:
    return kSS_Zero;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CBloodFlowerMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Zero:
  case kSS_Attack:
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

void CBloodFlowerMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CBloodFlowerMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CBloodFlowerMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CBloodFlowerMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CBloodFlowerMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrBloodFlowerMP1& properties = Properties< SLdrBloodFlowerMP1 >();
  const CAnimationParametersMP1 animation = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(
      properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor = NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(
      properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(mgr, CEntityInfoMP1(this, kST_BloodFlower), EntityGOC()->Placement().mTransform,
                  model,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned),
                  properties.mPodEffectDescId, properties.mProjectileDescId, actor,
                  properties.x320_,
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.x380_),
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mProjectileDamage),
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mPodDamage),
                  properties.x330_, properties.x340_, properties.x350_, properties.x3f8_,
                  properties.x360_, properties.mSoundId);
}

COMPONENT_SIZE(CBloodFlowerMP1GOC)

CGameObjectComponent* LoadBloodFlowerMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrBloodFlowerMP1& from = static_cast< const SLdrBloodFlowerMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (gpResourceFactory->GetTypeById(patterned.GetAnimationParameters().GetACSFile()) != 'CHPR') {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CBloodFlowerMP1GOC >(in, info);
}

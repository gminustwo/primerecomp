#include "MetroidPrime/Components/CMagdoliteMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMagdoliteMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"
#include "MetroidPrime/Weapons/CFlameInfoMP1.hpp"

COMPONENT_CASTS_SOURCE(CMagdoliteMP1GOC, 0xb0c4378e)

CMagdoliteMP1GOC::CMagdoliteMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CMagdoliteMP1GOC, 0xb0c4378e)

void CMagdoliteMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x577e9d9e:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xade03e1d:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xb6f20efa:
    OnAction_Start(mgr, msg);
    break;
  case 0xbc09cf04:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CMagdoliteMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xade03e1d};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xbc09cf04};
  case kSM_Start:
    return NScriptMsg::EScriptAction{0xb6f20efa};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x577e9d9e};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CMagdoliteMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x577e9d9e:
    return kSM_ToggleActive;
  case 0xade03e1d:
    return kSM_Activate;
  case 0xb6f20efa:
    return kSM_Start;
  case 0xbc09cf04:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CMagdoliteMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x250a0868};
  case kSS_Arrived:
    return NScriptMsg::EScriptEvent{0x40d2db45};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x9dc207ed};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0x27142718};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x68d55b5};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x3fd0c1ec};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0xb048c642};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0xadc4b226};
  case kSS_Damage:
    return NScriptMsg::EScriptEvent{0x89a5e057};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CMagdoliteMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x68d55b5:
    return kSS_Dead;
  case 0x250a0868:
    return kSS_Active;
  case 0x27142718:
    return kSS_Attack;
  case 0x3fd0c1ec:
    return kSS_MassiveDeath;
  case 0x40d2db45:
    return kSS_Arrived;
  case 0x89a5e057:
    return kSS_Damage;
  case 0x9dc207ed:
    return kSS_Inactive;
  case 0xadc4b226:
    return kSS_AboutToMassivelyDie;
  case 0xb048c642:
    return kSS_DeathRattle;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CMagdoliteMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Arrived:
  case kSS_Inactive:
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

void CMagdoliteMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CMagdoliteMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMagdoliteMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMagdoliteMP1GOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMagdoliteMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CMagdoliteMP1GOC)

CGameObjectComponent* LoadMagdoliteMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrMagdoliteMP1& from = static_cast< const SLdrMagdoliteMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CMagdoliteMP1GOC >(in, info);
}

void CMagdoliteMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrMagdoliteMP1& properties = Properties< SLdrMagdoliteMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(CEntityInfoMP1(this, kST_Magdolite), EntityGOC()->Placement().mTransform, model,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned), actor,
                  properties.mHeadTrackAngle, properties.mLosAngle,
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mFlameThrowerDamage),
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mHeadContactDamage),
                  NTypedefToMP1Type::SLdrVulnerabilityToVulnerabilityMP1(properties.mHeadVuln),
                  NTypedefToMP1Type::SLdrVulnerabilityToVulnerabilityMP1(properties.mBodyVuln),
                  properties.mHeadlessModel, properties.mHeadlessSkin, properties.mMinHp, properties.mInitialDelay,
                  properties.mMinDelay, properties.mMaxDelay,
                  NTypedefToMP1Type::SLdrFlameThrowerInfo_MP1TypedefToFlameInfoMP1(properties.mFlameThrowerInfo),
                  properties.x4a8_, properties.x4ac_, properties.x4b0_, properties.x4b4_);
}

#include "MetroidPrime/Components/CChozoGhostMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrChozoGhostMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CChozoGhostMP1GOC, 0x84b92d36)

CChozoGhostMP1GOC::CChozoGhostMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CChozoGhostMP1GOC, 0x84b92d36)

void CChozoGhostMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1ce4fa72:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x25474c0c:
    OnAction_Alert(mgr, msg);
    break;
  case 0x26c8b391:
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
  case 0xae16ca9f:
    OnAction_Action(mgr, msg);
    break;
  case 0xe1cc2ad5:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CChozoGhostMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x1ce4fa72};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xe1cc2ad5};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x26c8b391};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0xae16ca9f};
  case kSM_Alert:
    return NScriptMsg::EScriptAction{0x25474c0c};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CChozoGhostMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x1ce4fa72:
    return kSM_Activate;
  case 0x25474c0c:
    return kSM_Alert;
  case 0x26c8b391:
    return kSM_ToggleActive;
  case 0xae16ca9f:
    return kSM_Action;
  case 0xe1cc2ad5:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CChozoGhostMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xd626b2f};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x67067324};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0xaddc73f2};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x31b8ad73};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x5b8d3c66};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x2de12175};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0x511a3195};
  case kSS_Damage:
    return NScriptMsg::EScriptEvent{0xeb0e20};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CChozoGhostMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0xeb0e20:
    return kSS_Damage;
  case 0xd626b2f:
    return kSS_Active;
  case 0x2de12175:
    return kSS_DeathRattle;
  case 0x31b8ad73:
    return kSS_Dead;
  case 0x511a3195:
    return kSS_AboutToMassivelyDie;
  case 0x5b8d3c66:
    return kSS_MassiveDeath;
  case 0x67067324:
    return kSS_Inactive;
  case 0xaddc73f2:
    return kSS_Attack;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CChozoGhostMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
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

void CChozoGhostMP1GOC::OnAction_Alert(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CChozoGhostMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CChozoGhostMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CChozoGhostMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CChozoGhostMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CChozoGhostMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CChozoGhostMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrChozoGhostMP1& properties = Properties< SLdrChozoGhostMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  [[clang::noinline]] mEntity.emplace(CEntityInfoMP1(this, kST_ChozoGhost), xf, model, actor,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned),
                  properties.mHearingRadius, properties.mFadeOutDelay, properties.mAttackDelay, properties.mFreezeTime,
                  properties.mProjectile1,
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mProjectileDamage1),
                  properties.mProjectile2,
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mProjectileDamage2),
                  CChozoGhostMP1::CBehaveChance(properties.mBehaveChance1),
                  CChozoGhostMP1::CBehaveChance(properties.mBehaveChance2),
                  CChozoGhostMP1::CBehaveChance(properties.mBehaveChance3), properties.mSoundImpact, properties.x430_,
                  properties.mSfxFadeIn, properties.mSfxFadeOut, properties.mBehaviorEnabled, properties.x438_,
                  CChozoGhostMP1::EStartStyle(properties.x43c_), properties.mHurlRecoverTime,
                  properties.mProjectileVisor, properties.mSoundProjectileVisor, properties.x444_, properties.x448_,
                  properties.mNearChance, properties.mMidChance, properties.x454_);
}

COMPONENT_SIZE(CChozoGhostMP1GOC)

CGameObjectComponent* LoadChozoGhostMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrChozoGhostMP1& from = static_cast< const SLdrChozoGhostMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CChozoGhostMP1GOC >(in, info);
}

#include "MetroidPrime/Components/CBurrowerMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBurrowerMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CBurrowerMP1GOC, 0x1c3d435d)

CBurrowerMP1GOC::CBurrowerMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CBurrowerMP1GOC, 0x1c3d435d)

void CBurrowerMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x90122fd:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x2baefe70:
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
  case 0x61f4f489:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CBurrowerMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x2baefe70};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x90122fd};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x61f4f489};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CBurrowerMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x90122fd:
    return kSM_Deactivate;
  case 0x2baefe70:
    return kSM_Activate;
  case 0x61f4f489:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CBurrowerMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x556b6b0e};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xdd5466ae};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0xb6b5a901};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0xdbfdf516};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0xe2e46be3};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x371c0e6e};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CBurrowerMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x371c0e6e:
    return kSS_DeathRattle;
  case 0x556b6b0e:
    return kSS_Active;
  case 0xb6b5a901:
    return kSS_Patrol;
  case 0xdbfdf516:
    return kSS_Dead;
  case 0xdd5466ae:
    return kSS_Inactive;
  case 0xe2e46be3:
    return kSS_MassiveDeath;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CBurrowerMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
    return true;
  default:
    return false;
  }
}

void CBurrowerMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CBurrowerMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CBurrowerMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CBurrowerMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CBurrowerMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrBurrowerMP1& properties = Properties< SLdrBurrowerMP1 >();
  const CAnimationParametersMP1 animation = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(
      properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor = NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(
      properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(mgr, CEntityInfoMP1(this, kST_Burrower), EntityGOC()->Placement().mTransform,
                  model,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned),
                  actor, properties.mJumpParticle, properties.mTrailParticle,
                  properties.mProjectile,
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mProjectileDamage),
                  properties.mVisorParticle, properties.mVisorSfx,
                  properties.mDeathExplosionParticle);
}

COMPONENT_SIZE(CBurrowerMP1GOC)

CGameObjectComponent* LoadBurrowerMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrBurrowerMP1& from = static_cast< const SLdrBurrowerMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CBurrowerMP1GOC >(in, info);
}

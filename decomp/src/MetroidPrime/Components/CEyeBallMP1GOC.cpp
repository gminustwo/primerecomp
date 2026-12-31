#include "MetroidPrime/Components/CEyeBallMP1GOC.hpp"

#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEyeBallMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

// The game inlines it; the name is a guess.
static inline const rstl::string& ValidAnimation(const rstl::string& name) {
  return name.empty() || CStringHashedCase(name) == CAnimResMPT::skInvalidAnimation
             ? CAnimResMPT::skInvalidAnimation.GetString()
             : name;
}

COMPONENT_CASTS_SOURCE(CEyeBallMP1GOC, 0xc963cc17)

CEyeBallMP1GOC::CEyeBallMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CEyeBallMP1GOC, 0xc963cc17)

void CEyeBallMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xbccc7dfd:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xbde230b2:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xc7b51d02:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xd5ed064c:
    OnAction_SetToZero(mgr, msg);
    break;
  case 0xed7eaa7f:
    OnAction_Alert(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CEyeBallMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xbde230b2};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xbccc7dfd};
  case kSM_SetToZero:
    return NScriptMsg::EScriptAction{0xd5ed064c};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xc7b51d02};
  case kSM_Alert:
    return NScriptMsg::EScriptAction{0xed7eaa7f};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CEyeBallMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0xbccc7dfd:
    return kSM_Deactivate;
  case 0xbde230b2:
    return kSM_Activate;
  case 0xc7b51d02:
    return kSM_ToggleActive;
  case 0xd5ed064c:
    return kSM_SetToZero;
  case 0xed7eaa7f:
    return kSM_Alert;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CEyeBallMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xd47e0a89};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x51779a8};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0xc772349a};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x8154f424};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x83f265e2};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0x35e28b0c};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CEyeBallMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x51779a8:
    return kSS_Inactive;
  case 0x35e28b0c:
    return kSS_AboutToMassivelyDie;
  case 0x8154f424:
    return kSS_MassiveDeath;
  case 0x83f265e2:
    return kSS_DeathRattle;
  case 0xc772349a:
    return kSS_Dead;
  case 0xd47e0a89:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CEyeBallMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Dead:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
    return true;
  default:
    return false;
  }
}

void CEyeBallMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CEyeBallMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CEyeBallMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CEyeBallMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CEyeBallMP1GOC::OnAction_Alert(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CEyeBallMP1GOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CEyeBallMP1GOC)

CGameObjectComponent* LoadEyeBallMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrEyeBallMP1& from = static_cast< const SLdrEyeBallMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CEyeBallMP1GOC >(in, info);
}

void CEyeBallMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrEyeBallMP1& properties = Properties< SLdrEyeBallMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(CPatternedMP1::EFlavorType(properties.mFlavor), CEntityInfoMP1(this, kST_Eyeball),
                  EntityGOC()->Placement().mTransform, model,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned),
                  properties.mAttackDelay, properties.mAttackStartTime, properties.mProjectile,
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mProjectileDamage),
                  properties.mBeamContactFxId, properties.mBeamPulseFxId, properties.mBeamTextureId,
                  properties.mBeamGlowTextureId, properties.x3e8_, ValidAnimation(properties.mAnim0),
                  ValidAnimation(properties.mAnim1), ValidAnimation(properties.mAnim2),
                  ValidAnimation(properties.mAnim3), properties.mBeamSfx, properties.mAttackDisabled, actor);
}

#include "MetroidPrime/Components/CPuddleToadGammaMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPuddleToadGammaMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CPuddleToadGammaMP1GOC, 0x719ee8c2)

CPuddleToadGammaMP1GOC::CPuddleToadGammaMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CPuddleToadGammaMP1GOC::~CPuddleToadGammaMP1GOC() {}

COMPONENT_TYPE_SOURCE(CPuddleToadGammaMP1GOC, 0x719ee8c2)

void CPuddleToadGammaMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xae48a91:
    OnAction_Deactivate_Legacy(mgr, msg);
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
  case 0x5bbc5b81:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0x5d1e53a2:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CPuddleToadGammaMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                 bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x5d1e53a2};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xae48a91};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x5bbc5b81};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CPuddleToadGammaMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                            bool b) const {
  switch (action.mValue) {
  case 0xae48a91:
    return kSM_Deactivate;
  case 0x5bbc5b81:
    return kSM_ToggleActive;
  case 0x5d1e53a2:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CPuddleToadGammaMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x15deb2fa};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x7ad98197};
  case kSS_Inside:
    return NScriptMsg::EScriptEvent{0x9731a436};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0x72316370};
  case kSS_CloseIn:
    return NScriptMsg::EScriptEvent{0x5bbca7a3};
  case kSS_Retreat:
    return NScriptMsg::EScriptEvent{0xf8d06ace};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0x73c14c84};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x30eceb11};
  case kSS_DeactivateState:
    return NScriptMsg::EScriptEvent{0x54675938};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x87ddadca};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x96049e9};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0x27c2a64f};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CPuddleToadGammaMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x96049e9:
    return kSS_DeathRattle;
  case 0x15deb2fa:
    return kSS_Active;
  case 0x27c2a64f:
    return kSS_AboutToMassivelyDie;
  case 0x30eceb11:
    return kSS_Dead;
  case 0x54675938:
    return kSS_DeactivateState;
  case 0x5bbca7a3:
    return kSS_CloseIn;
  case 0x72316370:
    return kSS_Attack;
  case 0x73c14c84:
    return kSS_Patrol;
  case 0x7ad98197:
    return kSS_Inactive;
  case 0x87ddadca:
    return kSS_MassiveDeath;
  case 0x9731a436:
    return kSS_Inside;
  case 0xf8d06ace:
    return kSS_Retreat;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CPuddleToadGammaMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Inside:
  case kSS_Attack:
  case kSS_CloseIn:
  case kSS_Retreat:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_DeactivateState:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
    return true;
  default:
    return false;
  }
}

void CPuddleToadGammaMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPuddleToadGammaMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPuddleToadGammaMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPuddleToadGammaMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

COMPONENT_CONSTRUCT(CPuddleToadGammaMP1GOC)
void CPuddleToadGammaMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CAnimationParametersMP1 animation = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(
      Properties< SLdrPuddleToadGammaMP1 >().mPatterned.mAnimSet);
  const CActorParametersMP1 actor = NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(
      Properties< SLdrPuddleToadGammaMP1 >().mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  const SLdrPuddleToadGammaMP1& properties = Properties< SLdrPuddleToadGammaMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_PuddleToadGamma), CPatternedMP1::EFlavorType(properties.mFlavor),
                  EntityGOC()->Placement().mTransform, model,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned), actor,
                  properties.mSuckForceMultiplier, properties.mSuckAngle, properties.mPlayerSuckRange,
                  NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.mLocalShootDir),
                  properties.mPlayerShootSpeed, properties.mShouldAttackWaitTime, properties.mSpotPlayerWaitTime,
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mPlayerShootDamage),
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.x348_), properties.mDcln);
}

COMPONENT_SIZE(CPuddleToadGammaMP1GOC)

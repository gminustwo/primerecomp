#include "MetroidPrime/Components/COmegaPirateMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Enemies/CElitePirateMP1.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrOmegaPirateMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Driver = {0xc5c39c18};
static const EComponentInterfaceType skDriverInterface = EComponentInterfaceType(0x25d40ac3);
static const NScriptMsg::EScriptEvent skSE_ShockWaveAttack = {0x586abfc5};

COMPONENT_CASTS_SOURCE(COmegaPirateMP1GOC, 0x7f2845c7)

COmegaPirateMP1GOC::COmegaPirateMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(COmegaPirateMP1GOC, 0x7f2845c7)

void COmegaPirateMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x2154834e:
    OnAction_Play(mgr, msg);
    break;
  case 0x33feb6f3: // or Play, Stop, Alert, Reset, Start, Action, SetToMax, Decrement, Increment, SetToZero, ToggleOpen, StopAndReset, ToggleActive, Activate_Legacy, Deactivate_Legacy: they do the same
  case 0xc2a8b8f4:
    OnAction_Open(mgr, msg);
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
  case 0x51ec1e69:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x65aee045:
    OnAction_Stop(mgr, msg);
    break;
  case 0x67223dc8:
    OnAction_StopAndReset(mgr, msg);
    break;
  case 0x7ec7cc51:
    OnAction_SetToMax(mgr, msg);
    break;
  case 0x863c9686:
    OnAction_SetToZero(mgr, msg);
    break;
  case 0x90dbc65a:
    OnAction_Decrement(mgr, msg);
    break;
  case 0xa192902f:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xa299c8cc:
    OnAction_Action(mgr, msg);
    break;
  case 0xac831e04:
    OnAction_Alert(mgr, msg);
    break;
  case 0xb1f75f28:
    OnAction_Reset(mgr, msg);
    break;
  case 0xe86f19b7:
    OnAction_Start(mgr, msg);
    break;
  case 0xf9989072:
    OnAction_Increment(mgr, msg);
    break;
  case 0xfdc33da7:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction COmegaPirateMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xfdc33da7};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x51ec1e69};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0x90dbc65a};
  case kSM_Increment:
    return NScriptMsg::EScriptAction{0xf9989072};
  case kSM_Open:
    return NScriptMsg::EScriptAction{0xc2a8b8f4};
  case kSM_Reset:
    return NScriptMsg::EScriptAction{0xb1f75f28};
  case kSM_SetToMax:
    return NScriptMsg::EScriptAction{0x7ec7cc51};
  case kSM_SetToZero:
    return NScriptMsg::EScriptAction{0x863c9686};
  case kSM_Start:
    return NScriptMsg::EScriptAction{0xe86f19b7};
  case kSM_Stop:
    return NScriptMsg::EScriptAction{0x65aee045};
  case kSM_StopAndReset:
    return NScriptMsg::EScriptAction{0x67223dc8};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xa192902f};
  case kSM_UNKM18:
    return NScriptMsg::EScriptAction{0x33feb6f3};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0xa299c8cc};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0x2154834e};
  case kSM_Alert:
    return NScriptMsg::EScriptAction{0xac831e04};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage COmegaPirateMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                        bool b) const {
  switch (action.mValue) {
  case 0x2154834e:
    return kSM_Play;
  case 0x33feb6f3:
    return kSM_UNKM18;
  case 0x51ec1e69:
    return kSM_Deactivate;
  case 0x65aee045:
    return kSM_Stop;
  case 0x67223dc8:
    return kSM_StopAndReset;
  case 0x7ec7cc51:
    return kSM_SetToMax;
  case 0x863c9686:
    return kSM_SetToZero;
  case 0x90dbc65a:
    return kSM_Decrement;
  case 0xa192902f:
    return kSM_ToggleActive;
  case 0xa299c8cc:
    return kSM_Action;
  case 0xac831e04:
    return kSM_Alert;
  case 0xb1f75f28:
    return kSM_Reset;
  case 0xc2a8b8f4:
    return kSM_Open;
  case 0xe86f19b7:
    return kSM_Start;
  case 0xf9989072:
    return kSM_Increment;
  case 0xfdc33da7:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent COmegaPirateMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xcde93e55};
  case kSS_Arrived:
    return NScriptMsg::EScriptEvent{0x354f1775};
  case kSS_Closed:
    return NScriptMsg::EScriptEvent{0x7043673};
  case kSS_Entered:
    return NScriptMsg::EScriptEvent{0x8587c8ad};
  case kSS_Exited:
    return NScriptMsg::EScriptEvent{0x2f49b841};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x461d3ad9};
  case kSS_Inside:
    return NScriptMsg::EScriptEvent{0x86f48c48};
  case kSS_MaxReached:
    return NScriptMsg::EScriptEvent{0x975099b};
  case kSS_Open:
    return NScriptMsg::EScriptEvent{0xa73c9a10};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0x8e27e196};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0x4881cdb0};
  case kSS_CloseIn:
    return NScriptMsg::EScriptEvent{0xe68171ce};
  case kSS_Retreat:
    return NScriptMsg::EScriptEvent{0x35060403};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0x8260f34d};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0xd97ddefc};
  case kSS_DeactivateState:
    return NScriptMsg::EScriptEvent{0x9fb5f29a};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x1bd4ac0};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0xea42c8f4};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0xbf2e4b60};
  case kSS_Damage:
    return NScriptMsg::EScriptEvent{0x8357e8dc};
  case kSS_Modify:
    return NScriptMsg::EScriptEvent{0x92b4825};
  case kSS_Default:
    return NScriptMsg::EScriptEvent{0xf61f05dc};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState COmegaPirateMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x1bd4ac0:
    return kSS_MassiveDeath;
  case 0x7043673:
    return kSS_Closed;
  case 0x92b4825:
    return kSS_Modify;
  case 0x975099b:
    return kSS_MaxReached;
  case 0x2f49b841:
    return kSS_Exited;
  case 0x35060403:
    return kSS_Retreat;
  case 0x354f1775:
    return kSS_Arrived;
  case 0x461d3ad9:
    return kSS_Inactive;
  case 0x4881cdb0:
    return kSS_Attack;
  case 0x8260f34d:
    return kSS_Patrol;
  case 0x8357e8dc:
    return kSS_Damage;
  case 0x8587c8ad:
    return kSS_Entered;
  case 0x86f48c48:
    return kSS_Inside;
  case 0x8e27e196:
    return kSS_Zero;
  case 0x9fb5f29a:
    return kSS_DeactivateState;
  case 0xa73c9a10:
    return kSS_Open;
  case 0xbf2e4b60:
    return kSS_AboutToMassivelyDie;
  case 0xcde93e55:
    return kSS_Active;
  case 0xd97ddefc:
    return kSS_Dead;
  case 0xe68171ce:
    return kSS_CloseIn;
  case 0xea42c8f4:
    return kSS_DeathRattle;
  case 0xf61f05dc:
    return kSS_Default;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool COmegaPirateMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Arrived:
  case kSS_Closed:
  case kSS_Entered:
  case kSS_Exited:
  case kSS_Inactive:
  case kSS_Inside:
  case kSS_MaxReached:
  case kSS_Open:
  case kSS_Zero:
  case kSS_Attack:
  case kSS_CloseIn:
  case kSS_Retreat:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_DeactivateState:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
  case kSS_Damage:
  case kSS_Modify:
  case kSS_Default:
    return true;
  default:
    return false;
  }
}

void COmegaPirateMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void COmegaPirateMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void COmegaPirateMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void COmegaPirateMP1GOC::OnAction_SetToMax(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void COmegaPirateMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void COmegaPirateMP1GOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void COmegaPirateMP1GOC::OnAction_Alert(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void COmegaPirateMP1GOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void COmegaPirateMP1GOC::OnAction_ToggleOpen(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void COmegaPirateMP1GOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void COmegaPirateMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void COmegaPirateMP1GOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void COmegaPirateMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void COmegaPirateMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void COmegaPirateMP1GOC::OnAction_Open(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void COmegaPirateMP1GOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void COmegaPirateMP1GOC::OnAction_StopAndReset(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(COmegaPirateMP1GOC)

CGameObjectComponent* LoadOmegaPirateMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrOmegaPirateMP1& from = static_cast< const SLdrOmegaPirateMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< COmegaPirateMP1GOC >(in, info);
}

void COmegaPirateMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrOmegaPirateMP1& properties = Properties< SLdrOmegaPirateMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.x218_);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(mgr, CEntityInfoMP1(this, kST_OmegaPirate), EntityGOC()->Placement().mTransform, model,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned), actor,
                  CElitePirateDataMP1(properties), properties.x420_, properties.mSkeletonModelId,
                  properties.x440_, properties.x588_, properties.x5a8_, properties.x5b8_);
}

void COmegaPirateMP1GOC::AreaEntitiesLoaded(CStateManager& mgr) {
  IMP1EntityBaseGOC::AreaEntitiesLoaded(mgr);
  if (mEntity.valid()) {
    mEntity->SetDriverId(FindLinkedComponent(mgr.GetObjectManager(), skSL_Driver, skDriverInterface));
  }
}

NScriptMsg::EScriptEvent COmegaPirateMP1GOC::GetShockWaveAttackScriptEvent() {
  return skSE_ShockWaveAttack;
}

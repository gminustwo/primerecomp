#include "MetroidPrime/Components/CMetroidPrimeStage2MP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMetroidPrimeStage2MP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_BrainIntensity = {0xdc0a29ca};
static const EComponentInterfaceType skRealNumberDriverInterface = EComponentInterfaceType(0xe1684060);
static const NScriptMsg::EScriptEvent skSE_ShockWaveAttack = {0x1c7cf539};

COMPONENT_CASTS_SOURCE(CMetroidPrimeStage2MP1GOC, 0x980ef312)

CMetroidPrimeStage2MP1GOC::CMetroidPrimeStage2MP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CMetroidPrimeStage2MP1GOC, 0x980ef312)

void CMetroidPrimeStage2MP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x9910c87:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xe225f45:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0x2ce65867:
    OnAction_SetToZero(mgr, msg);
    break;
  case 0x3018e25a:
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
  case 0x614056bd:
    OnAction_Start(mgr, msg);
    break;
  case 0x90a79570:
    OnAction_Stop(mgr, msg);
    break;
  case 0xf4263ce2:
    OnAction_Action(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CMetroidPrimeStage2MP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                    bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x3018e25a};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x9910c87};
  case kSM_SetToZero:
    return NScriptMsg::EScriptAction{0x2ce65867};
  case kSM_Start:
    return NScriptMsg::EScriptAction{0x614056bd};
  case kSM_Stop:
    return NScriptMsg::EScriptAction{0x90a79570};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xe225f45};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0xf4263ce2};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CMetroidPrimeStage2MP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                               bool b) const {
  switch (action.mValue) {
  case 0x9910c87:
    return kSM_Deactivate;
  case 0xe225f45:
    return kSM_ToggleActive;
  case 0x2ce65867:
    return kSM_SetToZero;
  case 0x3018e25a:
    return kSM_Activate;
  case 0x614056bd:
    return kSM_Start;
  case 0x90a79570:
    return kSM_Stop;
  case 0xf4263ce2:
    return kSM_Action;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CMetroidPrimeStage2MP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x9bb9cbb5};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x80b47f3};
  case kSS_Open:
    return NScriptMsg::EScriptEvent{0x66179e3c};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0x4e059dbf};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0xb9a83d82};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0xb2447860};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x43854a25};
  case kSS_CameraTarget:
    return NScriptMsg::EScriptEvent{0xe7cab56a};
  case kSS_DeactivateState:
    return NScriptMsg::EScriptEvent{0xdda560c5};
  case kSS_Play:
    return NScriptMsg::EScriptEvent{0xa85a8d6a};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x874ead6a};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x547f98e};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0xdc336b0e};
  case kSS_ScanDone:
    return NScriptMsg::EScriptEvent{0x3115fb79};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CMetroidPrimeStage2MP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x547f98e:
    return kSS_DeathRattle;
  case 0x80b47f3:
    return kSS_Inactive;
  case 0x3115fb79:
    return kSS_ScanDone;
  case 0x43854a25:
    return kSS_Dead;
  case 0x4e059dbf:
    return kSS_Zero;
  case 0x66179e3c:
    return kSS_Open;
  case 0x874ead6a:
    return kSS_MassiveDeath;
  case 0x9bb9cbb5:
    return kSS_Active;
  case 0xa85a8d6a:
    return kSS_Play;
  case 0xb2447860:
    return kSS_Patrol;
  case 0xb9a83d82:
    return kSS_Attack;
  case 0xdc336b0e:
    return kSS_AboutToMassivelyDie;
  case 0xdda560c5:
    return kSS_DeactivateState;
  case 0xe7cab56a:
    return kSS_CameraTarget;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CMetroidPrimeStage2MP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Open:
  case kSS_Zero:
  case kSS_Attack:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_CameraTarget:
  case kSS_DeactivateState:
  case kSS_Play:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
  case kSS_ScanDone:
    return true;
  default:
    return false;
  }
}

void CMetroidPrimeStage2MP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidPrimeStage2MP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CMetroidPrimeStage2MP1GOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidPrimeStage2MP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidPrimeStage2MP1GOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidPrimeStage2MP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidPrimeStage2MP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidPrimeStage2MP1GOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CMetroidPrimeStage2MP1GOC)

CGameObjectComponent* LoadMetroidPrimeStage2MP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrMetroidPrimeStage2MP1& from = static_cast< const SLdrMetroidPrimeStage2MP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CMetroidPrimeStage2MP1GOC >(in, info);
}

void CMetroidPrimeStage2MP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrMetroidPrimeStage2MP1& properties = Properties< SLdrMetroidPrimeStage2MP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(mgr, CEntityInfoMP1(this, kST_MetroidPrimeStage2), EntityGOC()->Placement().mTransform, model,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned), actor,
                  properties.mParticle1, NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mContactDamage),
                  properties.mElectric, properties.mSfxId, properties.mParticle2, properties.x368_, properties.x378_);
}

void CMetroidPrimeStage2MP1GOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  IMP1EntityBaseGOC::EntityLoaded(mgr, info);
  if (mEntity.valid()) {
    mEntity->SetBrainIntensityDriverId(
        FindLinkedComponent(mgr.GetObjectManager(), skSL_BrainIntensity, skRealNumberDriverInterface));
  }
}

NScriptMsg::EScriptEvent CMetroidPrimeStage2MP1GOC::GetShockWaveAttackScriptEvent() {
  return skSE_ShockWaveAttack;
}

#include "MetroidPrime/Components/CRidleyMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRidleyMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_BodyDamageReaction = {0xe4fd20f7};
static const EComponentInterfaceType skRealNumberDriverInterface = EComponentInterfaceType(0xe1684060);

COMPONENT_CASTS_SOURCE(CRidleyMP1GOC, 0x4f9d71ec)

CRidleyMP1GOC::CRidleyMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CRidleyMP1GOC, 0x4f9d71ec)

void CRidleyMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x8c87198:
    OnAction_DisableShadow(mgr, msg);
    break;
  case 0x10f5e544:
    OnAction_Play(mgr, msg);
    break;
  case 0x3ae5a9e2:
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
  case 0x6f83bc1e:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xa0ec9efd:
    OnAction_Reset(mgr, msg);
    break;
  case 0xb6bd6c94:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xdfd1b896:
    OnAction_EnableShadow(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CRidleyMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x3ae5a9e2};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x6f83bc1e};
  case kSM_Reset:
    return NScriptMsg::EScriptAction{0xa0ec9efd};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xb6bd6c94};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0x10f5e544};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CRidleyMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x10f5e544:
    return kSM_Play;
  case 0x3ae5a9e2:
    return kSM_Activate;
  case 0x6f83bc1e:
    return kSM_Deactivate;
  case 0xa0ec9efd:
    return kSM_Reset;
  case 0xb6bd6c94:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CRidleyMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xb6b48d62};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x81cc12f3};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0x5d6796d2};
  case kSS_Retreat:
    return NScriptMsg::EScriptEvent{0x3420d66e};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0x7ebfc5d5};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0xde98262d};
  case kSS_CameraPath:
    return NScriptMsg::EScriptEvent{0xca0a395e};
  case kSS_CameraTarget:
    return NScriptMsg::EScriptEvent{0xf9b18825};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x1c64f194};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x27ce6490};
  case kSS_ScanDone:
    return NScriptMsg::EScriptEvent{0x8b752914};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CRidleyMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x1c64f194:
    return kSS_MassiveDeath;
  case 0x27ce6490:
    return kSS_DeathRattle;
  case 0x3420d66e:
    return kSS_Retreat;
  case 0x5d6796d2:
    return kSS_Attack;
  case 0x7ebfc5d5:
    return kSS_Patrol;
  case 0x81cc12f3:
    return kSS_Inactive;
  case 0x8b752914:
    return kSS_ScanDone;
  case 0xb6b48d62:
    return kSS_Active;
  case 0xca0a395e:
    return kSS_CameraPath;
  case 0xde98262d:
    return kSS_Dead;
  case 0xf9b18825:
    return kSS_CameraTarget;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CRidleyMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Attack:
  case kSS_Retreat:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_CameraPath:
  case kSS_CameraTarget:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
  case kSS_ScanDone:
    return true;
  default:
    return false;
  }
}

void CRidleyMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRidleyMP1GOC::OnAction_StartWingBurnCinematic(CStateManager& mgr, const CScriptMsg& msg) {}

void CRidleyMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRidleyMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRidleyMP1GOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRidleyMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CRidleyMP1GOC)

CGameObjectComponent* LoadRidleyMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrRidleyMP1& from = static_cast< const SLdrRidleyMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CRidleyMP1GOC >(in, info);
}

void CRidleyMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrRidleyMP1& properties = Properties< SLdrRidleyMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(mgr, CEntityInfoMP1(this, kST_Ridley), EntityGOC()->Placement().mTransform, model,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned), actor,
                  properties);
}

void CRidleyMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
  mEntity.clear();
}

void CRidleyMP1GOC::OnAction_EnableShadow(CStateManager& mgr, const CScriptMsg& msg) {
  if (mEntity.valid()) {
    mEntity->SetShadowEnabled(true);
  }
}

void CRidleyMP1GOC::OnAction_DisableShadow(CStateManager& mgr, const CScriptMsg& msg) {
  if (mEntity.valid()) {
    mEntity->SetShadowEnabled(false);
  }
}

void CRidleyMP1GOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  IMP1EntityBaseGOC::EntityLoaded(mgr, info);
  if (mEntity.valid()) {
    mEntity->SetBodyDamageReactionDriverId(
        FindLinkedComponent(mgr.GetObjectManager(), skSL_BodyDamageReaction, skRealNumberDriverInterface));
  }
}

#include "MetroidPrime/Components/CFlaahgraTentacleMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlaahgraTentacleMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CFlaahgraTentacleMP1GOC, 0x30a6b6de)

CFlaahgraTentacleMP1GOC::CFlaahgraTentacleMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CFlaahgraTentacleMP1GOC, 0x30a6b6de)

void CFlaahgraTentacleMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x2700171c:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x411379c2:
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x7dd23c94:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x8e46071f:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0x8f2de41a:
    OnAction_Play(mgr, msg);
    break;
  case 0xe08081b2:
    OnAction_Close(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CFlaahgraTentacleMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x2700171c};
  case kSM_Close:
    return NScriptMsg::EScriptAction{0xe08081b2};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x7dd23c94};
  case kSM_Open:
    return NScriptMsg::EScriptAction{0x411379c2};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x8e46071f};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0x8f2de41a};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CFlaahgraTentacleMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x2700171c:
    return kSM_Activate;
  case 0x411379c2:
    return kSM_Open;
  case 0x7dd23c94:
    return kSM_Deactivate;
  case 0x8e46071f:
    return kSM_ToggleActive;
  case 0x8f2de41a:
    return kSM_Play;
  case 0xe08081b2:
    return kSM_Close;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CFlaahgraTentacleMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x47a77b19};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x8329eac9};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0xdde51c22};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0xa190d14e};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0xe6a48862};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x2600a200};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x4f1be6df};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0x99017164};
  case kSS_Modify:
    return NScriptMsg::EScriptEvent{0x8ee4b93f};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CFlaahgraTentacleMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x2600a200:
    return kSS_MassiveDeath;
  case 0x47a77b19:
    return kSS_Active;
  case 0x4f1be6df:
    return kSS_DeathRattle;
  case 0x8329eac9:
    return kSS_Inactive;
  case 0x8ee4b93f:
    return kSS_Modify;
  case 0x99017164:
    return kSS_AboutToMassivelyDie;
  case 0xa190d14e:
    return kSS_Patrol;
  case 0xdde51c22:
    return kSS_Attack;
  case 0xe6a48862:
    return kSS_Dead;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CFlaahgraTentacleMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Attack:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
  case kSS_Modify:
    return true;
  default:
    return false;
  }
}

void CFlaahgraTentacleMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlaahgraTentacleMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlaahgraTentacleMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlaahgraTentacleMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CFlaahgraTentacleMP1GOC::OnAction_Open(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlaahgraTentacleMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlaahgraTentacleMP1GOC::OnAction_Close(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlaahgraTentacleMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrFlaahgraTentacleMP1& properties = Properties< SLdrFlaahgraTentacleMP1 >();
  const CAnimationParametersMP1 animation = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(
      properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor = NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(
      properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(CEntityInfoMP1(this, kST_FlaahgraTentacle), EntityGOC()->Placement().mTransform,
                  model,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned),
                  actor);
}

COMPONENT_SIZE(CFlaahgraTentacleMP1GOC)

CGameObjectComponent* LoadFlaahgraTentacleMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrFlaahgraTentacleMP1& from = static_cast< const SLdrFlaahgraTentacleMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CFlaahgraTentacleMP1GOC >(in, info);
}

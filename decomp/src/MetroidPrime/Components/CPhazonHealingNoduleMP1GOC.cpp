#include "MetroidPrime/Components/CPhazonHealingNoduleMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPhazonHealingNoduleMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CPhazonHealingNoduleMP1GOC, 0xa68d2eb5)

CPhazonHealingNoduleMP1GOC::CPhazonHealingNoduleMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CPhazonHealingNoduleMP1GOC::~CPhazonHealingNoduleMP1GOC() {}

COMPONENT_TYPE_SOURCE(CPhazonHealingNoduleMP1GOC, 0xa68d2eb5)

void CPhazonHealingNoduleMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x228d187a:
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
  case 0x577da2d7:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x8cb54e76:
    OnAction_Increment(mgr, msg);
    break;
  case 0xbe8442de:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xc437a0e6:
    OnAction_Reset(mgr, msg);
    break;
  case 0xe70acb97:
    OnAction_Decrement(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CPhazonHealingNoduleMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                     bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xbe8442de};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x577da2d7};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0xe70acb97};
  case kSM_Increment:
    return NScriptMsg::EScriptAction{0x8cb54e76};
  case kSM_Reset:
    return NScriptMsg::EScriptAction{0xc437a0e6};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x228d187a};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CPhazonHealingNoduleMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                                bool b) const {
  switch (action.mValue) {
  case 0x228d187a:
    return kSM_ToggleActive;
  case 0x577da2d7:
    return kSM_Deactivate;
  case 0x8cb54e76:
    return kSM_Increment;
  case 0xbe8442de:
    return kSM_Activate;
  case 0xc437a0e6:
    return kSM_Reset;
  case 0xe70acb97:
    return kSM_Decrement;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CPhazonHealingNoduleMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x52da6080};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xc908319a};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0x9896e575};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0x6ab7cfd1};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x4427643b};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0xb26db2e6};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0x7f6d9c51};
  case kSS_Damage:
    return NScriptMsg::EScriptEvent{0xdbb416bd};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CPhazonHealingNoduleMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x4427643b:
    return kSS_Dead;
  case 0x52da6080:
    return kSS_Active;
  case 0x6ab7cfd1:
    return kSS_Patrol;
  case 0x7f6d9c51:
    return kSS_AboutToMassivelyDie;
  case 0x9896e575:
    return kSS_Attack;
  case 0xb26db2e6:
    return kSS_DeathRattle;
  case 0xc908319a:
    return kSS_Inactive;
  case 0xdbb416bd:
    return kSS_Damage;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CPhazonHealingNoduleMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Attack:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
  case kSS_Damage:
    return true;
  default:
    return false;
  }
}

void CPhazonHealingNoduleMP1GOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPhazonHealingNoduleMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPhazonHealingNoduleMP1GOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPhazonHealingNoduleMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPhazonHealingNoduleMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPhazonHealingNoduleMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPhazonHealingNoduleMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CPhazonHealingNoduleMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CAnimationParametersMP1 animation = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(
      Properties< SLdrPhazonHealingNoduleMP1 >().mPatterned.mAnimSet);
  const CActorParametersMP1 actor = NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(
      Properties< SLdrPhazonHealingNoduleMP1 >().mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(
      Properties< SLdrPhazonHealingNoduleMP1 >().mPatterned);
  const SLdrPhazonHealingNoduleMP1& properties = Properties< SLdrPhazonHealingNoduleMP1 >();
  mEntity.emplace(mgr, CEntityInfoMP1(this, kST_PhazonHealingNodule), EntityGOC()->Placement().mTransform, model,
                  actor, patterned, properties.mParticleDescId, properties.mActorLctr);
}

COMPONENT_SIZE(CPhazonHealingNoduleMP1GOC)

CGameObjectComponent* LoadPhazonHealingNoduleMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrPhazonHealingNoduleMP1& from = static_cast< const SLdrPhazonHealingNoduleMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CPhazonHealingNoduleMP1GOC >(in, info);
}

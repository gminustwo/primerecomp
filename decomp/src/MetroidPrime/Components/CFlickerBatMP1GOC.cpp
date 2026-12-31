#include "MetroidPrime/Components/CFlickerBatMP1GOC.hpp"

#include "Kyoto/IFactory.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlickerBatMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CFlickerBatMP1GOC, 0x1a03f50a)

CFlickerBatMP1GOC::CFlickerBatMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CFlickerBatMP1GOC, 0x1a03f50a)

void CFlickerBatMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x3795dde5:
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
  case 0x5ceee5af:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x7eddee10:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x9209a507:
    OnAction_Play(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CFlickerBatMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x7eddee10};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x5ceee5af};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x3795dde5};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0x9209a507};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CFlickerBatMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x3795dde5:
    return kSM_ToggleActive;
  case 0x5ceee5af:
    return kSM_Deactivate;
  case 0x7eddee10:
    return kSM_Activate;
  case 0x9209a507:
    return kSM_Play;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CFlickerBatMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x4d76aa93};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x45aa3095};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0x1831ae85};
  case kSS_CloseIn:
    return NScriptMsg::EScriptEvent{0xb708989d};
  case kSS_Retreat:
    return NScriptMsg::EScriptEvent{0x1d90a722};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0x274c4766};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0xbc3e5bdd};
  case kSS_DeactivateState:
    return NScriptMsg::EScriptEvent{0x8541b5bc};
  case kSS_Play:
    return NScriptMsg::EScriptEvent{0xf2e33ef7};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0xeb2378c6};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0xea219a11};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0x7f7ef8c4};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CFlickerBatMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x1831ae85:
    return kSS_Attack;
  case 0x1d90a722:
    return kSS_Retreat;
  case 0x274c4766:
    return kSS_Patrol;
  case 0x45aa3095:
    return kSS_Inactive;
  case 0x4d76aa93:
    return kSS_Active;
  case 0x7f7ef8c4:
    return kSS_AboutToMassivelyDie;
  case 0x8541b5bc:
    return kSS_DeactivateState;
  case 0xb708989d:
    return kSS_CloseIn;
  case 0xbc3e5bdd:
    return kSS_Dead;
  case 0xea219a11:
    return kSS_DeathRattle;
  case 0xeb2378c6:
    return kSS_MassiveDeath;
  case 0xf2e33ef7:
    return kSS_Play;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CFlickerBatMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Attack:
  case kSS_CloseIn:
  case kSS_Retreat:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_DeactivateState:
  case kSS_Play:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
    return true;
  default:
    return false;
  }
}

void CFlickerBatMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlickerBatMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlickerBatMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CFlickerBatMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlickerBatMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlickerBatMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrFlickerBatMP1& properties = Properties< SLdrFlickerBatMP1 >();
  const CAnimationParametersMP1 animation = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(
      properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor = NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(
      properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(CPatternedMP1::EFlavorType(properties.mFlavor),
                  CEntityInfoMP1(this, kST_FlickerBat), EntityGOC()->Placement().mTransform, model,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned),
                  CPatternedMP1::EColliderType(properties.x304_), properties.mStartsVisible, actor, properties.mEnableLineOfSight);
}

COMPONENT_SIZE(CFlickerBatMP1GOC)

CGameObjectComponent* LoadFlickerBatMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrFlickerBatMP1& from = static_cast< const SLdrFlickerBatMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (gpResourceFactory->GetTypeById(patterned.GetAnimationParameters().GetACSFile()) != 'CHPR') {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CFlickerBatMP1GOC >(in, info);
}

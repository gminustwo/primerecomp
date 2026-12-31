#include "MetroidPrime/Components/CIceSheegothMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIceSheegothMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CIceSheegothMP1GOC, 0xcbe62855)

CIceSheegothMP1GOC::CIceSheegothMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CIceSheegothMP1GOC, 0xcbe62855)

void CIceSheegothMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x41518e5:
    OnAction_Play(mgr, msg);
    break;
  case 0x30b126c3:
    OnAction_Start(mgr, msg);
    break;
  case 0x40c5fc5d:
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
  case 0x806683a0:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xb197b6ea:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CIceSheegothMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xb197b6ea};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x40c5fc5d};
  case kSM_Start:
    return NScriptMsg::EScriptAction{0x30b126c3};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x806683a0};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0x41518e5};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CIceSheegothMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                        bool b) const {
  switch (action.mValue) {
  case 0x41518e5:
    return kSM_Play;
  case 0x30b126c3:
    return kSM_Start;
  case 0x40c5fc5d:
    return kSM_Deactivate;
  case 0x806683a0:
    return kSM_ToggleActive;
  case 0xb197b6ea:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CIceSheegothMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xafb79553};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x866513d9};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0x7fd485bd};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0xb837214d};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0xac9d9ca};
  case kSS_DeactivateState:
    return NScriptMsg::EScriptEvent{0x58131731};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x9d0b4106};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x2a5f41c3};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0xf551fff5};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CIceSheegothMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0xac9d9ca:
    return kSS_Dead;
  case 0x2a5f41c3:
    return kSS_DeathRattle;
  case 0x58131731:
    return kSS_DeactivateState;
  case 0x7fd485bd:
    return kSS_Attack;
  case 0x866513d9:
    return kSS_Inactive;
  case 0x9d0b4106:
    return kSS_MassiveDeath;
  case 0xafb79553:
    return kSS_Active;
  case 0xb837214d:
    return kSS_Patrol;
  case 0xf551fff5:
    return kSS_AboutToMassivelyDie;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CIceSheegothMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Attack:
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

void CIceSheegothMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CIceSheegothMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CIceSheegothMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CIceSheegothMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CIceSheegothMP1GOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CIceSheegothMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CIceSheegothMP1GOC)

CGameObjectComponent* LoadIceSheegothMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrIceSheegothMP1& from = static_cast< const SLdrIceSheegothMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CIceSheegothMP1GOC >(in, info);
}

void CIceSheegothMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrIceSheegothMP1& properties = Properties< SLdrIceSheegothMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(mgr, CEntityInfoMP1(this, kST_IceSheegoth), EntityGOC()->Placement().mTransform, model,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned), actor,
                  properties);
}

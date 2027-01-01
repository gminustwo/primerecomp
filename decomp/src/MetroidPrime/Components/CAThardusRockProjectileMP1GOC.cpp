#include "MetroidPrime/Components/CAThardusRockProjectileMP1GOC.hpp"

#include "Kyoto/Animation/CStaticResMPT.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAThardusRockProjectileMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CAThardusRockProjectileMP1GOC, 0x2249224e)

CAThardusRockProjectileMP1GOC::CAThardusRockProjectileMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CAThardusRockProjectileMP1GOC::~CAThardusRockProjectileMP1GOC() {}

COMPONENT_TYPE_SOURCE(CAThardusRockProjectileMP1GOC, 0x2249224e)

void CAThardusRockProjectileMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x13aa077b:
    OnAction_Action(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x48aa1dd6:
    OnAction_Deactivate_Legacy(mgr, msg);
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
  case 0xa337dbad:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xcff651eb:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CAThardusRockProjectileMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xa337dbad};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x48aa1dd6};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xcff651eb};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0x13aa077b};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CAThardusRockProjectileMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x13aa077b:
    return kSM_Action;
  case 0x48aa1dd6:
    return kSM_Deactivate;
  case 0xa337dbad:
    return kSM_Activate;
  case 0xcff651eb:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CAThardusRockProjectileMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x590823ac};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xc86b440d};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0xed87365d};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0x43250ed7};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0x2692653d};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0xe4da0551};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CAThardusRockProjectileMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x2692653d:
    return kSS_Patrol;
  case 0x43250ed7:
    return kSS_Attack;
  case 0x590823ac:
    return kSS_Active;
  case 0xc86b440d:
    return kSS_Inactive;
  case 0xe4da0551:
    return kSS_Dead;
  case 0xed87365d:
    return kSS_Zero;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CAThardusRockProjectileMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Zero:
  case kSS_Attack:
  case kSS_Patrol:
  case kSS_Dead:
    return true;
  default:
    return false;
  }
}

void CAThardusRockProjectileMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAThardusRockProjectileMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CAThardusRockProjectileMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAThardusRockProjectileMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAThardusRockProjectileMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAThardusRockProjectileMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrAThardusRockProjectileMP1& properties = Properties< SLdrAThardusRockProjectileMP1 >();
  const CPatternedInfoMP1 patterned =
      NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CAnimResMPT character = AnimResOf(patterned.GetAnimationParameters(), EntityGOC()->Placement().mScale);
  const CModelDataMP1 model(mgr, *this, character, CAnimDataMP1::kTM_Unknown0,
                            CModelLightingDataMP1::FromParams(actor));
  const CStaticResMPT rock(properties.x300_, CScale3f(1.f, 1.f, 1.f));
  rstl::vector< CModelDataMP1 > rocks;
  rocks.reserve(3);
  rocks.push_back(CModelDataMP1(*this, rock, CModelLightingDataMP1::FromParams(actor)));
  mEntity.emplace(CEntityInfoMP1(this, kST_ThardusRockProjectile), EntityGOC()->Placement().mTransform, model, actor,
                  patterned, rocks, properties.x310_, properties.x320_);
}

COMPONENT_SIZE(CAThardusRockProjectileMP1GOC)

CGameObjectComponent* LoadAThardusRockProjectileMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrAThardusRockProjectileMP1& from = static_cast< const SLdrAThardusRockProjectileMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CAThardusRockProjectileMP1GOC >(in, info);
}

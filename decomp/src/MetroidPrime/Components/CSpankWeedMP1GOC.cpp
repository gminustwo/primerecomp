#include "MetroidPrime/Components/CSpankWeedMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSpankWeedMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CSpankWeedMP1GOC, 0x705b28fc)

CSpankWeedMP1GOC::CSpankWeedMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CSpankWeedMP1GOC::~CSpankWeedMP1GOC() {}

COMPONENT_TYPE_SOURCE(CSpankWeedMP1GOC, 0x705b28fc)

void CSpankWeedMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x46f635df:
    OnAction_Activate_Legacy(mgr, msg);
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
  case 0x59dc94fa:
    OnAction_Decrement(mgr, msg);
    break;
  case 0x6ebd0934:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xea01cbe5:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CSpankWeedMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x46f635df};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x6ebd0934};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0x59dc94fa};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xea01cbe5};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CSpankWeedMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x46f635df:
    return kSM_Activate;
  case 0x59dc94fa:
    return kSM_Decrement;
  case 0x6ebd0934:
    return kSM_Deactivate;
  case 0xea01cbe5:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CSpankWeedMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xbe12ada8};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x300c7d90};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0xb74e6a0f};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0xd6d0cd21};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x7ae27947};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0xd7fa540a};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CSpankWeedMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x300c7d90:
    return kSS_Inactive;
  case 0x7ae27947:
    return kSS_DeathRattle;
  case 0xb74e6a0f:
    return kSS_Attack;
  case 0xbe12ada8:
    return kSS_Active;
  case 0xd6d0cd21:
    return kSS_Patrol;
  case 0xd7fa540a:
    return kSS_AboutToMassivelyDie;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CSpankWeedMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Attack:
  case kSS_Patrol:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
    return true;
  default:
    return false;
  }
}

void CSpankWeedMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpankWeedMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CSpankWeedMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpankWeedMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpankWeedMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CSpankWeedMP1GOC)

CGameObjectComponent* LoadSpankWeedMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrSpankWeedMP1& from = static_cast< const SLdrSpankWeedMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CSpankWeedMP1GOC >(in, info);
}

void CSpankWeedMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrSpankWeedMP1& properties = Properties< SLdrSpankWeedMP1 >();
  const CPatternedInfoMP1 patterned =
      NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const float maxDetectionRange = properties.mMaxDetectionRange;
  const float maxHearingRange = properties.mMaxHearingRange;
  const float maxSightRange = properties.mMaxSightRange;
  const float hideTime = properties.mHideTime;
  const CAnimResMPT animRes = AnimResOf(patterned.GetAnimationParameters(), EntityGOC()->Placement().mScale);
  const CModelDataMP1 model(mgr, *this, animRes, CAnimDataMP1::kTM_Unknown0,
                            CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(CEntityInfoMP1(this, kST_SpankWeed), EntityGOC()->Placement().mTransform, model, actor, patterned,
                  maxDetectionRange, maxHearingRange, maxSightRange, hideTime);
}


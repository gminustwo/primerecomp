#include "MetroidPrime/Components/CFireFleaMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFireFleaMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CFireFleaMP1GOC, 0x52ebc2a7)

CFireFleaMP1GOC::CFireFleaMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CFireFleaMP1GOC, 0x52ebc2a7)

void CFireFleaMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x457337b3:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x493e9c5c:
    OnAction_ToggleActive(mgr, msg);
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
  case 0xb5ad7ff6:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CFireFleaMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x457337b3};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xb5ad7ff6};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x493e9c5c};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CFireFleaMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x457337b3:
    return kSM_Activate;
  case 0x493e9c5c:
    return kSM_ToggleActive;
  case 0xb5ad7ff6:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CFireFleaMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x9b98687d};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x203b7fd6};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0xcc499d80};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x5a647c75};
  case kSS_DeactivateState:
    return NScriptMsg::EScriptEvent{0xdec14cc3};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x723e75ac};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0xfbef95de};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0x3485f7b};
  case kSS_ScanDone:
    return NScriptMsg::EScriptEvent{0x51015d73};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CFireFleaMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x3485f7b:
    return kSS_AboutToMassivelyDie;
  case 0x203b7fd6:
    return kSS_Inactive;
  case 0x51015d73:
    return kSS_ScanDone;
  case 0x5a647c75:
    return kSS_Dead;
  case 0x723e75ac:
    return kSS_MassiveDeath;
  case 0x9b98687d:
    return kSS_Active;
  case 0xcc499d80:
    return kSS_Patrol;
  case 0xdec14cc3:
    return kSS_DeactivateState;
  case 0xfbef95de:
    return kSS_DeathRattle;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CFireFleaMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_DeactivateState:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
  case kSS_ScanDone:
    return true;
  default:
    return false;
  }
}

void CFireFleaMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFireFleaMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CFireFleaMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFireFleaMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFireFleaMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrFireFleaMP1& properties = Properties< SLdrFireFleaMP1 >();
  const CAnimationParametersMP1 animation = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(
      properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor = NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(
      properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(CEntityInfoMP1(this, kST_FireFlea), EntityGOC()->Placement().mTransform, model,
                  actor,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned),
                  properties.x300_);
}

COMPONENT_SIZE(CFireFleaMP1GOC)

CGameObjectComponent* LoadFireFleaMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrFireFleaMP1& from = static_cast< const SLdrFireFleaMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CFireFleaMP1GOC >(in, info);
}

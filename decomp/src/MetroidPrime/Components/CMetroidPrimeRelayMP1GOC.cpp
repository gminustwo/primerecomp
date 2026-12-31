#include "MetroidPrime/Components/CMetroidPrimeRelayMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMetroidPrimeRelayMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"
#include "rstl/reserved_vector.hpp"

COMPONENT_CASTS_SOURCE(CMetroidPrimeRelayMP1GOC, 0x622f6b23)

CMetroidPrimeRelayMP1GOC::CMetroidPrimeRelayMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CMetroidPrimeRelayMP1GOC, 0x622f6b23)

void CMetroidPrimeRelayMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xde5950b:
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
  case 0x4cd616b9:
    OnAction_Action(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x6d6a2ad3:
    OnAction_Start(mgr, msg);
    break;
  case 0x91ff226b:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0x96391320:
    OnAction_SetToZero(mgr, msg);
    break;
  case 0xbc8326b4:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xdb646206:
    OnAction_Play(mgr, msg);
    break;
  case 0xf4625731:
    OnAction_Stop(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CMetroidPrimeRelayMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                   bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xde5950b};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xbc8326b4};
  case kSM_SetToZero:
    return NScriptMsg::EScriptAction{0x96391320};
  case kSM_Start:
    return NScriptMsg::EScriptAction{0x6d6a2ad3};
  case kSM_Stop:
    return NScriptMsg::EScriptAction{0xf4625731};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x91ff226b};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0x4cd616b9};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0xdb646206};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CMetroidPrimeRelayMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                              bool b) const {
  switch (action.mValue) {
  case 0xde5950b:
    return kSM_Activate;
  case 0x4cd616b9:
    return kSM_Action;
  case 0x6d6a2ad3:
    return kSM_Start;
  case 0x91ff226b:
    return kSM_ToggleActive;
  case 0x96391320:
    return kSM_SetToZero;
  case 0xbc8326b4:
    return kSM_Deactivate;
  case 0xdb646206:
    return kSM_Play;
  case 0xf4625731:
    return kSM_Stop;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CMetroidPrimeRelayMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x70d4811};
  case kSS_Entered:
    return NScriptMsg::EScriptEvent{0xa9a2a496};
  case kSS_Exited:
    return NScriptMsg::EScriptEvent{0x6d364643};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x5e7e92d2};
  case kSS_MaxReached:
    return NScriptMsg::EScriptEvent{0x65e7b8be};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0x3a409ced};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0x1ef9434e};
  case kSS_CloseIn:
    return NScriptMsg::EScriptEvent{0x7601f95e};
  case kSS_Retreat:
    return NScriptMsg::EScriptEvent{0xbda4a47b};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0x33700c63};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x610e8c3};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0xcb08318e};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CMetroidPrimeRelayMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x610e8c3:
    return kSS_Dead;
  case 0x70d4811:
    return kSS_Active;
  case 0x1ef9434e:
    return kSS_Attack;
  case 0x33700c63:
    return kSS_Patrol;
  case 0x3a409ced:
    return kSS_Zero;
  case 0x5e7e92d2:
    return kSS_Inactive;
  case 0x65e7b8be:
    return kSS_MaxReached;
  case 0x6d364643:
    return kSS_Exited;
  case 0x7601f95e:
    return kSS_CloseIn;
  case 0xa9a2a496:
    return kSS_Entered;
  case 0xbda4a47b:
    return kSS_Retreat;
  case 0xcb08318e:
    return kSS_DeathRattle;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CMetroidPrimeRelayMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Entered:
  case kSS_Exited:
  case kSS_Inactive:
  case kSS_MaxReached:
  case kSS_Zero:
  case kSS_Attack:
  case kSS_CloseIn:
  case kSS_Retreat:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_DeathRattle:
    return true;
  default:
    return false;
  }
}

void CMetroidPrimeRelayMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidPrimeRelayMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidPrimeRelayMP1GOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidPrimeRelayMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidPrimeRelayMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidPrimeRelayMP1GOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidPrimeRelayMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CMetroidPrimeRelayMP1GOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidPrimeRelayMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CMetroidPrimeRelayMP1GOC)

CGameObjectComponent* LoadMetroidPrimeRelayMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrMetroidPrimeRelayMP1& from = static_cast< const SLdrMetroidPrimeRelayMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned =
      NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mMetroidPrimeData.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CMetroidPrimeRelayMP1GOC >(in, info);
}

void CMetroidPrimeRelayMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrMetroidPrimeRelayMP1& properties = Properties< SLdrMetroidPrimeRelayMP1 >();
  rstl::reserved_vector< CMetroidPrimeMP1::CMetroidPrimeAttackWeights, 4 > weights;
  weights.push_back(CMetroidPrimeMP1::CMetroidPrimeAttackWeights(properties.x78_));
  weights.push_back(CMetroidPrimeMP1::CMetroidPrimeAttackWeights(properties.xb4_));
  weights.push_back(CMetroidPrimeMP1::CMetroidPrimeAttackWeights(properties.xf0_));
  weights.push_back(CMetroidPrimeMP1::CMetroidPrimeAttackWeights(properties.x12c_));
  mEntity.emplace(CEntityInfoMP1(this, kST_MetroidPrimeStage1), EntityGOC()->Placement().mTransform,
                  EntityGOC()->Placement().mScale,
                  CMetroidPrimeDataMP1(properties.mMetroidPrimeData, EntityGOC()->GetAreaAssetId()), properties.x1304_,
                  properties.x1308_, properties.x130c_, properties.x1310_, properties.x1320_, properties.x1314_,
                  NTypedefToMP1Type::SLdrHealthToHealthInfoMP1(properties.x60_),
                  NTypedefToMP1Type::SLdrHealthToHealthInfoMP1(properties.x6c_), properties.x48_, properties.x1318_,
                  properties.x131c_, weights);
}

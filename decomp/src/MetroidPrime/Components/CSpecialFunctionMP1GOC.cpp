#define MPR_GUID_TEXT
#include "MetroidPrime/Components/CSpecialFunctionMP1GOC.hpp"

#include "Kyoto/CGuid.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSpecialFunctionMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

static const CColor4f kBlack(0.f, 0.f, 0.f, 1.f);

COMPONENT_CASTS_SOURCE(CSpecialFunctionMP1GOC, 0x71337f4f)

CSpecialFunctionMP1GOC::CSpecialFunctionMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CSpecialFunctionMP1GOC::~CSpecialFunctionMP1GOC() {}

COMPONENT_TYPE_SOURCE(CSpecialFunctionMP1GOC, 0x71337f4f)

void CSpecialFunctionMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x38dce549:
    OnAction_Decrement(mgr, msg);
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
  case 0x4c0ce580:
    OnAction_Start(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x58fa6924:
    OnAction_SetToZero(mgr, msg);
    break;
  case 0x830246f3:
    OnAction_Increment(mgr, msg);
    break;
  case 0x96451312:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xaffbda8e:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xcccf30e2:
    OnAction_Play(mgr, msg);
    break;
  case 0xd5be6778:
    OnAction_Action(mgr, msg);
    break;
  case 0xe60cb590:
    OnAction_SetToMax(mgr, msg);
    break;
  case 0xf75d49dd:
    OnAction_Stop(mgr, msg);
    break;
  case 0xfdf00e17:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

void CSpecialFunctionMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CSpecialFunctionMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x96451312};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xfdf00e17};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0x38dce549};
  case kSM_Increment:
    return NScriptMsg::EScriptAction{0x830246f3};
  case kSM_SetToMax:
    return NScriptMsg::EScriptAction{0xe60cb590};
  case kSM_SetToZero:
    return NScriptMsg::EScriptAction{0x58fa6924};
  case kSM_Start:
    return NScriptMsg::EScriptAction{0x4c0ce580};
  case kSM_Stop:
    return NScriptMsg::EScriptAction{0xf75d49dd};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xaffbda8e};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0xd5be6778};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0xcccf30e2};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CSpecialFunctionMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x38dce549:
    return kSM_Decrement;
  case 0x4c0ce580:
    return kSM_Start;
  case 0x58fa6924:
    return kSM_SetToZero;
  case 0x830246f3:
    return kSM_Increment;
  case 0x96451312:
    return kSM_Activate;
  case 0xaffbda8e:
    return kSM_ToggleActive;
  case 0xcccf30e2:
    return kSM_Play;
  case 0xd5be6778:
    return kSM_Action;
  case 0xe60cb590:
    return kSM_SetToMax;
  case 0xf75d49dd:
    return kSM_Stop;
  case 0xfdf00e17:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CSpecialFunctionMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xf37a6cc7};
  case kSS_Closed:
    return NScriptMsg::EScriptEvent{0x290f7c1f};
  case kSS_Entered:
    return NScriptMsg::EScriptEvent{0x2ecb1913};
  case kSS_Exited:
    return NScriptMsg::EScriptEvent{0x74d998b4};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xc060c3b5};
  case kSS_MaxReached:
    return NScriptMsg::EScriptEvent{0x52583665};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0x58951d90};
  case kSS_Play:
    return NScriptMsg::EScriptEvent{0x6b565a4c};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CSpecialFunctionMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x290f7c1f:
    return kSS_Closed;
  case 0x2ecb1913:
    return kSS_Entered;
  case 0x52583665:
    return kSS_MaxReached;
  case 0x58951d90:
    return kSS_Zero;
  case 0x6b565a4c:
    return kSS_Play;
  case 0x74d998b4:
    return kSS_Exited;
  case 0xc060c3b5:
    return kSS_Inactive;
  case 0xf37a6cc7:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CSpecialFunctionMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Closed:
  case kSS_Entered:
  case kSS_Exited:
  case kSS_Inactive:
  case kSS_MaxReached:
  case kSS_Zero:
  case kSS_Play:
    return true;
  default:
    return false;
  }
}

void CSpecialFunctionMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpecialFunctionMP1GOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpecialFunctionMP1GOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpecialFunctionMP1GOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpecialFunctionMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CSpecialFunctionMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpecialFunctionMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpecialFunctionMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpecialFunctionMP1GOC::OnAction_SetToMax(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpecialFunctionMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpecialFunctionMP1GOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpecialFunctionMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CSpecialFunctionMP1GOC)

CGameObjectComponent* LoadSpecialFunctionMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrSpecialFunctionMP1& from = static_cast< const SLdrSpecialFunctionMP1& >(*info.mProperties);
  if (from.mSpecialFunction == 0x2f) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CSpecialFunctionMP1GOC >(in, info);
}

void CSpecialFunctionMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrSpecialFunctionMP1& properties = Properties< SLdrSpecialFunctionMP1 >();
  mEntity.emplace(
      CEntityInfoMP1(this, kST_SpecialFunction), EntityGOC()->Placement().mTransform,
      CScriptSpecialFunctionMP1::ESpecialFunction(properties.mSpecialFunction), properties.mLocatorName,
      properties.x7c_, properties.x80_, properties.x84_, properties.x8c_, CVector3f::skZeroVector, kBlack,
      CDamageInfoMP1(), properties.mMasterLayer.x0_,
      properties.mMasterLayer.x10_.empty() ? kInvalidEditorId : CGuid::FromString(properties.mMasterLayer.x10_),
      CPlayerStateMP1::EItemType(properties.mItemType), properties.x20_, properties.x30_, properties.x40_,
      kInvalidUniqueId);
}


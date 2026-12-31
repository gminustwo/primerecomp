#include "MetroidPrime/Components/CEnvFxDensityControllerMP1GOC.hpp"

#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEnvFxManagerMP1.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEnvFxDensityControllerMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

static constexpr CColor4f skBlack(0.0f, 0.0f, 0.0f, 1.0f);

COMPONENT_CASTS_SOURCE(CEnvFxDensityControllerMP1GOC, 0x3c832ec7)

CEnvFxDensityControllerMP1GOC::CEnvFxDensityControllerMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CEnvFxDensityControllerMP1GOC::~CEnvFxDensityControllerMP1GOC() {}

COMPONENT_TYPE_SOURCE(CEnvFxDensityControllerMP1GOC, 0x3c832ec7)

void CEnvFxDensityControllerMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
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
  case 0x49dc3d26:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x582c90b4:
    OnAction_Action(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x75fb97df:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x7afff257:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CEnvFxDensityControllerMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x75fb97df};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x49dc3d26};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x7afff257};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0x582c90b4};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CEnvFxDensityControllerMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x49dc3d26:
    return kSM_Deactivate;
  case 0x582c90b4:
    return kSM_Action;
  case 0x75fb97df:
    return kSM_Activate;
  case 0x7afff257:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CEnvFxDensityControllerMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x1140bc14};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x38734084};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CEnvFxDensityControllerMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x1140bc14:
    return kSS_Active;
  case 0x38734084:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CEnvFxDensityControllerMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CEnvFxDensityControllerMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CEnvFxDensityControllerMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CEnvFxDensityControllerMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CEnvFxDensityControllerMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CEnvFxDensityControllerMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrEnvFxDensityControllerMP1& properties = Properties< SLdrEnvFxDensityControllerMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_EnvFxDensityController), EntityGOC()->Placement().mTransform,
                  CScriptSpecialFunctionMP1::ESpecialFunction(0x30), rstl::string_l(""), properties.mDensity,
                  float(properties.mMaxDensityDeltaSpeed), 0.0f, 0.0f, CVector3f::skZeroVector,
                  skBlack, CDamageInfoMP1(), CObjectId::Invalid(), CGuid::skInvalidGuidBase,
                  CPlayerStateMP1::EItemType(-1), CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(),
                  kInvalidUniqueId);
}

void CEnvFxDensityControllerMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  GameLogicMP1(mgr).GetEnvFxManager()->SetColorIntensity(Properties< SLdrEnvFxDensityControllerMP1 >().x10_);
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_CONSTRUCT(CEnvFxDensityControllerMP1GOC)
COMPONENT_SIZE(CEnvFxDensityControllerMP1GOC)

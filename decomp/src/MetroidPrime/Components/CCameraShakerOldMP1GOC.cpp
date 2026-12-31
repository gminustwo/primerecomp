#include "MetroidPrime/Components/CCameraShakerOldMP1GOC.hpp"

#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraShakerOldMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CCameraShakerOldMP1GOC, 0x9b0f9c29)

CCameraShakerOldMP1GOC::CCameraShakerOldMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CCameraShakerOldMP1GOC::~CCameraShakerOldMP1GOC() {}

COMPONENT_TYPE_SOURCE(CCameraShakerOldMP1GOC, 0x9b0f9c29)

void CCameraShakerOldMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x2d97e80e:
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
  case 0x7a44c1a7:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x9bd9089c:
    OnAction_Action(mgr, msg);
    break;
  case 0xf5c43e90:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CCameraShakerOldMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                 bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xf5c43e90};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x7a44c1a7};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x2d97e80e};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0x9bd9089c};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CCameraShakerOldMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                            bool b) const {
  switch (action.mValue) {
  case 0x2d97e80e:
    return kSM_ToggleActive;
  case 0x7a44c1a7:
    return kSM_Deactivate;
  case 0x9bd9089c:
    return kSM_Action;
  case 0xf5c43e90:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CCameraShakerOldMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x659e0d9e};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x935a878a};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CCameraShakerOldMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x659e0d9e:
    return kSS_Active;
  case 0x935a878a:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CCameraShakerOldMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CCameraShakerOldMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraShakerOldMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CCameraShakerOldMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraShakerOldMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraShakerOldMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraShakerOldMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrCameraShakerOldMP1& properties = Properties< SLdrCameraShakerOldMP1 >();
  const float duration = properties.mDuration;
  const CCameraShakeEnvelope amX(0, 0.f, 0.f, duration, properties.x8_ * 2.f);
  const CCameraShakeEnvelope amY(0, 0.f, 0.f, duration, properties.x10_ * 2.f);
  const CCameraShakeEnvelope amZ(0, 0.f, 0.f, duration, properties.x18_ * 2.f);
  const CCameraShakeEnvelope fmX(0, 0.f, 0.f, duration * 0.5f, 3.f);
  const CCameraShakeEnvelope fmY(0, 0.f, 0.f, duration * 0.5f, 0.f);
  const CCameraShakeEnvelope fmZ(0, 0.f, 0.f, duration * 0.5f, 3.f);
  const CCameraShakeDataMP1 shakeData = CCameraShakeDataMP1::CreateFromData(
      CCameraShakeAxisData(1, amX, fmX), CCameraShakeAxisData::NoMotion(), CCameraShakeAxisData(1, amZ, fmZ),
      properties.mDuration, false, 100.f, properties.mOverrideDuration, properties.mOverrideDistance,
      properties.mUseOverride, NCameraShakeDataMP1::ECameraShakerOverrideType(properties.mCameraShakerOverrideTypeMP1),
      properties.mOverrideMagnitude, properties.mOscillationMagnitude, properties.mOscillationPeriod,
      properties.mUseRotation, properties.x3c_, properties.x40_, properties.x44_,
      NCameraShakeDataMP1::ECameraShakerRotationOverrideDirection(properties.mCameraShakerRotationOverrideDirection));
  mEntity.emplace(CEntityInfoMP1(this, kST_CameraShaker), shakeData);
}

COMPONENT_CONSTRUCT(CCameraShakerOldMP1GOC)
COMPONENT_SIZE(CCameraShakerOldMP1GOC)

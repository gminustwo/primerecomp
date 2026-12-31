#include "MetroidPrime/Components/CCameraShakerNewMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraShakerNewMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CCameraShakerNewMP1GOC, 0x99dfc912)

CCameraShakerNewMP1GOC::CCameraShakerNewMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CCameraShakerNewMP1GOC::~CCameraShakerNewMP1GOC() {}

COMPONENT_TYPE_SOURCE(CCameraShakerNewMP1GOC, 0x99dfc912)

void CCameraShakerNewMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xd27c7f0:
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
  case 0x50e318fb:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xef4b4ed3:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xf18c5fee:
    OnAction_Action(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CCameraShakerNewMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                 bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x50e318fb};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xef4b4ed3};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xd27c7f0};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0xf18c5fee};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CCameraShakerNewMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                            bool b) const {
  switch (action.mValue) {
  case 0xd27c7f0:
    return kSM_ToggleActive;
  case 0x50e318fb:
    return kSM_Activate;
  case 0xef4b4ed3:
    return kSM_Deactivate;
  case 0xf18c5fee:
    return kSM_Action;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CCameraShakerNewMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xaca79043};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x1e251ac};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CCameraShakerNewMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x1e251ac:
    return kSS_Inactive;
  case 0xaca79043:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CCameraShakerNewMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CCameraShakerNewMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraShakerNewMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraShakerNewMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CCameraShakerNewMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraShakerNewMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraShakerNewMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CVector3f position = EntityGOC()->Placement().mTranslation;
  const SLdrCameraShakerNewMP1& properties = Properties< SLdrCameraShakerNewMP1 >();
  const CCameraShakeDataMP1 shakeData = CCameraShakeDataMP1::CreateNoOverrideShakeData(
      NTypedefToMP1Type::SLdrFlags2_MP1TypedefToFlags(properties.mFlags), properties.mGeneralData.mDuration, position,
      properties.mGeneralData.mSfxDist,
      NTypedefToMP1Type::SLdrHorizontalMotion2_MP1TypedefToCameraShakeAxisData(properties.mShakerX),
      NTypedefToMP1Type::SLdrHorizontalMotion2_MP1TypedefToCameraShakeAxisData(properties.mShakerY),
      NTypedefToMP1Type::SLdrHorizontalMotion2_MP1TypedefToCameraShakeAxisData(properties.mShakerZ));
  mEntity.emplace(CEntityInfoMP1(this, kST_NewCameraShaker), shakeData);
}

COMPONENT_CONSTRUCT(CCameraShakerNewMP1GOC)
COMPONENT_SIZE(CCameraShakerNewMP1GOC)

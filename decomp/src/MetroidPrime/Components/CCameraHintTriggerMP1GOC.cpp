#include "MetroidPrime/Components/CCameraHintTriggerMP1GOC.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraHintTriggerMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"
#include "MetroidPrime/ScriptObjects/CCameraHintTriggerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptTriggerMP1.hpp"

COMPONENT_CASTS_SOURCE(CCameraHintTriggerMP1GOC, 0x4ca870ef)

CCameraHintTriggerMP1GOC::CCameraHintTriggerMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CCameraHintTriggerMP1GOC, 0x4ca870ef)

void CCameraHintTriggerMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x299b14b0:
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
  case 0x72f5d6cd:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0x9cd95188:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CCameraHintTriggerMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                   bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x9cd95188};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x299b14b0};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x72f5d6cd};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CCameraHintTriggerMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                              bool b) const {
  switch (action.mValue) {
  case 0x299b14b0:
    return kSM_Deactivate;
  case 0x72f5d6cd:
    return kSM_ToggleActive;
  case 0x9cd95188:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CCameraHintTriggerMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x931bb07c};
  case kSS_Entered:
    return NScriptMsg::EScriptEvent{0x6185c567};
  case kSS_Exited:
    return NScriptMsg::EScriptEvent{0x7f088626};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x60ec7fde};
  case kSS_Inside:
    return NScriptMsg::EScriptEvent{0xa7e0167f};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CCameraHintTriggerMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x60ec7fde:
    return kSS_Inactive;
  case 0x6185c567:
    return kSS_Entered;
  case 0x7f088626:
    return kSS_Exited;
  case 0x931bb07c:
    return kSS_Active;
  case 0xa7e0167f:
    return kSS_Inside;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CCameraHintTriggerMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Entered:
  case kSS_Exited:
  case kSS_Inactive:
  case kSS_Inside:
    return true;
  default:
    return false;
  }
}

void CCameraHintTriggerMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraHintTriggerMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraHintTriggerMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

CCameraHintTriggerMP1GOC::~CCameraHintTriggerMP1GOC() {}

void CCameraHintTriggerMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CEntityGOC& entity = *EntityGOC();
  const CVector3f half = entity.Placement().mScale * 0.5f;
  const SLdrCameraHintTriggerMP1& properties = Properties< SLdrCameraHintTriggerMP1 >();
  const bool deactivateOnEntered = properties.mDeactivateOnEntered;
  const bool deactivateOnExited = properties.mDeactivateOnExited;
  if (entity.Placement().mTransform.GetRotation() == CTransform4f::skIdentity) {
    const CEntityInfoMP1 entityInfo(this, kST_CameraHintTrigger);
    const CDamageInfoMP1 noDamage;
    mEntity.reset(NEW CScriptTriggerMP1(entityInfo, entity.Placement().mTranslation, CAABox(-half, half), noDamage,
                                        CVector3f::skZeroVector, CScriptTriggerMP1::kTFL_DetectPlayer,
                                        deactivateOnEntered, deactivateOnExited, false, false));
  } else {
    const CEntityInfoMP1 entityInfo(this, kST_CameraHintTrigger);
    mEntity.reset(NEW CCameraHintTriggerMP1(entityInfo, half, entity.Placement().mTransform, deactivateOnEntered,
                                            deactivateOnExited));
  }
}

void CCameraHintTriggerMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  mEntity.reset(nullptr);
  SetEntityMP1(nullptr);
}

COMPONENT_CONSTRUCT(CCameraHintTriggerMP1GOC)
COMPONENT_SIZE(CCameraHintTriggerMP1GOC)

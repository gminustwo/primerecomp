#include "MetroidPrime/Components/CCameraPitchVolumeMP1GOC.hpp"

#include "Kyoto/Math/CRelAngle.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraPitchVolumeMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CCameraPitchVolumeMP1GOC, 0x176f6f27)

CCameraPitchVolumeMP1GOC::CCameraPitchVolumeMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CCameraPitchVolumeMP1GOC, 0x176f6f27)

void CCameraPitchVolumeMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xb37b359d:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xbc5616a3:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xc11ea544:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CCameraPitchVolumeMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                   bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xb37b359d};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xbc5616a3};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xc11ea544};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CCameraPitchVolumeMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                              bool b) const {
  switch (action.mValue) {
  case 0xb37b359d:
    return kSM_Activate;
  case 0xbc5616a3:
    return kSM_Deactivate;
  case 0xc11ea544:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CCameraPitchVolumeMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x709e44cd};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x9522d597};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CCameraPitchVolumeMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x709e44cd:
    return kSS_Active;
  case 0x9522d597:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CCameraPitchVolumeMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CCameraPitchVolumeMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraPitchVolumeMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraPitchVolumeMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraPitchVolumeMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CCameraPitchVolumeMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrCameraPitchVolumeMP1& properties = Properties< SLdrCameraPitchVolumeMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_CameraPitchVolume), EntityGOC()->Placement().mScale,
                  EntityGOC()->Placement().mTransform, CRelAngle::FromRadians(properties.mUpPitch * 0.017453292f),
                  CRelAngle::FromRadians(properties.mDownPitch * 0.017453292f), properties.mMaxInterpDistance);
}

COMPONENT_CONSTRUCT(CCameraPitchVolumeMP1GOC)
COMPONENT_SIZE(CCameraPitchVolumeMP1GOC)

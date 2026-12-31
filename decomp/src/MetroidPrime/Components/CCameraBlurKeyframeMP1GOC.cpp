#include "MetroidPrime/Components/CCameraBlurKeyframeMP1GOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrCameraBlurKeyframeMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

static const NScriptMsg::EScriptEvent skInterpolateInComplete = {0x7edaf875}; // the names are guesses
static const NScriptMsg::EScriptEvent skInterpolateOutComplete = {0x726bde30};

COMPONENT_CASTS_SOURCE(CCameraBlurKeyframeMP1GOC, 0xcc92b31b)

CCameraBlurKeyframeMP1GOC::CCameraBlurKeyframeMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CCameraBlurKeyframeMP1GOC::~CCameraBlurKeyframeMP1GOC() {}

COMPONENT_TYPE_SOURCE(CCameraBlurKeyframeMP1GOC, 0xcc92b31b)

void CCameraBlurKeyframeMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x5887d7d:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x1b5f1673:
    OnAction_Increment(mgr, msg);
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
  case 0x898b0da1:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xa5586472:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xe79ad55e:
    OnAction_Decrement(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CCameraBlurKeyframeMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                    bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xa5586472};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x5887d7d};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0xe79ad55e};
  case kSM_Increment:
    return NScriptMsg::EScriptAction{0x1b5f1673};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x898b0da1};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CCameraBlurKeyframeMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                               bool b) const {
  switch (action.mValue) {
  case 0x5887d7d:
    return kSM_Deactivate;
  case 0x1b5f1673:
    return kSM_Increment;
  case 0x898b0da1:
    return kSM_ToggleActive;
  case 0xa5586472:
    return kSM_Activate;
  case 0xe79ad55e:
    return kSM_Decrement;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CCameraBlurKeyframeMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x39e9ec38};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x5404549e};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CCameraBlurKeyframeMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x39e9ec38:
    return kSS_Active;
  case 0x5404549e:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CCameraBlurKeyframeMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CCameraBlurKeyframeMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraBlurKeyframeMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraBlurKeyframeMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraBlurKeyframeMP1GOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraBlurKeyframeMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CCameraBlurKeyframeMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraBlurKeyframeMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrCameraBlurKeyframeMP1& properties = Properties< SLdrCameraBlurKeyframeMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_CameraBlurKeyframe), properties.mType, properties.mAmount, properties.x10_,
                  properties.mTimeIn, properties.mTimeOut);
}

const NScriptMsg::EScriptEvent& CCameraBlurKeyframeMP1GOC::GetInterpolateInCompleteEvent() const {
  return skInterpolateInComplete;
}

const NScriptMsg::EScriptEvent& CCameraBlurKeyframeMP1GOC::GetInterpolateOutCompleteEvent() const {
  return skInterpolateOutComplete;
}

COMPONENT_CONSTRUCT(CCameraBlurKeyframeMP1GOC)
COMPONENT_SIZE(CCameraBlurKeyframeMP1GOC)

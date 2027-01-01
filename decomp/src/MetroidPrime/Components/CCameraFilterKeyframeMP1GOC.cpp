#include "MetroidPrime/Components/CCameraFilterKeyframeMP1GOC.hpp"

#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraFilterKeyframeMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

static const NScriptMsg::EScriptEvent skInterpolateInComplete = {0x2506aafc}; // the names are guesses
static const NScriptMsg::EScriptEvent skInterpolateOutComplete = {0x35a6b967};

COMPONENT_CASTS_SOURCE(CCameraFilterKeyframeMP1GOC, 0x750702ea)

CCameraFilterKeyframeMP1GOC::CCameraFilterKeyframeMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CCameraFilterKeyframeMP1GOC::~CCameraFilterKeyframeMP1GOC() {}

COMPONENT_TYPE_SOURCE(CCameraFilterKeyframeMP1GOC, 0x750702ea)

void CCameraFilterKeyframeMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1174275:
    OnAction_Decrement(mgr, msg);
    break;
  case 0x1673e576:
    OnAction_Increment(mgr, msg);
    break;
  case 0x3bd8dda2:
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
  case 0x5acf9a7b:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x70447b3c:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CCameraFilterKeyframeMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                      bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x70447b3c};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x5acf9a7b};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0x1174275};
  case kSM_Increment:
    return NScriptMsg::EScriptAction{0x1673e576};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x3bd8dda2};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CCameraFilterKeyframeMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                                 bool b) const {
  switch (action.mValue) {
  case 0x1174275:
    return kSM_Decrement;
  case 0x1673e576:
    return kSM_Increment;
  case 0x3bd8dda2:
    return kSM_ToggleActive;
  case 0x5acf9a7b:
    return kSM_Deactivate;
  case 0x70447b3c:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CCameraFilterKeyframeMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xed2349d7};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x7e531d83};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CCameraFilterKeyframeMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x7e531d83:
    return kSS_Inactive;
  case 0xed2349d7:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CCameraFilterKeyframeMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CCameraFilterKeyframeMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraFilterKeyframeMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CCameraFilterKeyframeMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraFilterKeyframeMP1GOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraFilterKeyframeMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraFilterKeyframeMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraFilterKeyframeMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrCameraFilterKeyframeMP1& properties = Properties< SLdrCameraFilterKeyframeMP1 >();
  const CColor4f color = properties.x50_ ? properties.x18_ : NTypedefToMP1Type::SLdrColorToColor4f(properties.mColor);
  mEntity.emplace(CEntityInfoMP1(this, kST_CameraFilterKeyframe), properties.mType, properties.mShape,
                  properties.mFilterIdx, properties.x44_, color, properties.mTimeIn, properties.mTimeOut,
                  properties.mTexture);
}

const NScriptMsg::EScriptEvent& CCameraFilterKeyframeMP1GOC::GetInterpolateInCompleteEvent() const {
  return skInterpolateInComplete;
}

const NScriptMsg::EScriptEvent& CCameraFilterKeyframeMP1GOC::GetInterpolateOutCompleteEvent() const {
  return skInterpolateOutComplete;
}

COMPONENT_CONSTRUCT(CCameraFilterKeyframeMP1GOC)
COMPONENT_SIZE(CCameraFilterKeyframeMP1GOC)

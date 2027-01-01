#include "MetroidPrime/Components/CColorModulateMP1GOC.hpp"

#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColorModulateMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CColorModulateMP1GOC, 0xa856f484)

CColorModulateMP1GOC::CColorModulateMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CColorModulateMP1GOC, 0xa856f484)

void CColorModulateMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x144d0f29:
    OnAction_Increment(mgr, msg);
    break;
  case 0x32125d3c:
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
  case 0x8ed2a8c7:
    OnAction_Decrement(mgr, msg);
    break;
  case 0xa82a8b69:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xf2efc9a1:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CColorModulateMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xf2efc9a1};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x32125d3c};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0x8ed2a8c7};
  case kSM_Increment:
    return NScriptMsg::EScriptAction{0x144d0f29};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xa82a8b69};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CColorModulateMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x144d0f29:
    return kSM_Increment;
  case 0x32125d3c:
    return kSM_Deactivate;
  case 0x8ed2a8c7:
    return kSM_Decrement;
  case 0xa82a8b69:
    return kSM_ToggleActive;
  case 0xf2efc9a1:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CColorModulateMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x9382f1d4};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x6de0756a};
  case kSS_MaxReached:
    return NScriptMsg::EScriptEvent{0x8efa6767};
  case kSS_Play:
    return NScriptMsg::EScriptEvent{0x4ee99d94};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CColorModulateMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x4ee99d94:
    return kSS_Play;
  case 0x6de0756a:
    return kSS_Inactive;
  case 0x8efa6767:
    return kSS_MaxReached;
  case 0x9382f1d4:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CColorModulateMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_MaxReached:
  case kSS_Play:
    return true;
  default:
    return false;
  }
}

void CColorModulateMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CColorModulateMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CColorModulateMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CColorModulateMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CColorModulateMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CColorModulateMP1GOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CColorModulateMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrColorModulateMP1& properties = Properties< SLdrColorModulateMP1 >();
  const CColor4f colorA =
      CColor4f::ScaleRGB(NTypedefToMP1Type::SLdrColorToColor4f(properties.mColorA), properties.x98_);
  const CColor4f colorB =
      CColor4f::ScaleRGB(NTypedefToMP1Type::SLdrColorToColor4f(properties.mColorB), properties.x9c_);
  mEntity.emplace(CEntityInfoMP1(this, kST_ColorModulate), colorA, colorB,
                  NColorModulateMP1::EBlendModeMP1(properties.mBlend_Mode), properties.mTimeA2B, properties.mTimeB2A, properties.x28_, properties.x60_, properties.mDoReverse,
                  properties.mResetTargetWhenDone, properties.mDepthCompare, properties.mDepthUpdate,
                  properties.mDepthBackwards, properties.xb1_, properties.xb2_, properties.xb3_, properties.xb4_,
                  properties.xb5_);
}

COMPONENT_CONSTRUCT(CColorModulateMP1GOC)
COMPONENT_SIZE(CColorModulateMP1GOC)

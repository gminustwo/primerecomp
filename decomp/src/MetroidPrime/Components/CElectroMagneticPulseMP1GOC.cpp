#include "MetroidPrime/Components/CElectroMagneticPulseMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrElectroMagneticPulseMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CElectroMagneticPulseMP1GOC, 0x7d070ef0)

COMPONENT_TYPE_SOURCE(CElectroMagneticPulseMP1GOC, 0x7d070ef0)

void CElectroMagneticPulseMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x4a7be884:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x96c99ce0:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xcb33b9b2:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CElectroMagneticPulseMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x4a7be884};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x96c99ce0};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xcb33b9b2};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CElectroMagneticPulseMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x4a7be884:
    return kSM_Activate;
  case 0x96c99ce0:
    return kSM_Deactivate;
  case 0xcb33b9b2:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CElectroMagneticPulseMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xdaba747f};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x2ed80287};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CElectroMagneticPulseMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x2ed80287:
    return kSS_Inactive;
  case 0xdaba747f:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CElectroMagneticPulseMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CElectroMagneticPulseMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CElectroMagneticPulseMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CElectroMagneticPulseMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CElectroMagneticPulseMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

CElectroMagneticPulseMP1GOC::CElectroMagneticPulseMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CElectroMagneticPulseMP1GOC::~CElectroMagneticPulseMP1GOC() {}

void CElectroMagneticPulseMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrElectroMagneticPulseMP1& properties = Properties< SLdrElectroMagneticPulseMP1 >();
  mEntity.emplace(mgr, CEntityInfoMP1(this, kST_EMPulse), EntityGOC()->Placement().mTransform,
                  properties.mInitialRadius, properties.mFinalRadius, properties.mDuration,
                  properties.mInterferenceDur, properties.x28_, properties.mInterferenceMag, properties.x30_,
                  properties.mParticleDesc);
}

COMPONENT_CONSTRUCT(CElectroMagneticPulseMP1GOC)
COMPONENT_SIZE(CElectroMagneticPulseMP1GOC)

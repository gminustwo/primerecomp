#include "MetroidPrime/Components/CPointOfInterestMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPointOfInterestMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CPointOfInterestMP1GOC, 0xd5c1882)

CPointOfInterestMP1GOC::CPointOfInterestMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CPointOfInterestMP1GOC::~CPointOfInterestMP1GOC() {}

COMPONENT_TYPE_SOURCE(CPointOfInterestMP1GOC, 0xd5c1882)

void CPointOfInterestMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xba1c7da4:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xfd6a5d68:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CPointOfInterestMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                 bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xba1c7da4};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xfd6a5d68};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CPointOfInterestMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                            bool b) const {
  switch (action.mValue) {
  case 0xba1c7da4:
    return kSM_Activate;
  case 0xfd6a5d68:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CPointOfInterestMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xaeadfba7};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x6a953bf5};
  case kSS_ScanDone:
    return NScriptMsg::EScriptEvent{0xb8f847a1};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CPointOfInterestMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x6a953bf5:
    return kSS_Inactive;
  case 0xaeadfba7:
    return kSS_Active;
  case 0xb8f847a1:
    return kSS_ScanDone;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CPointOfInterestMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_ScanDone:
    return true;
  default:
    return false;
  }
}

void CPointOfInterestMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CPointOfInterestMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPointOfInterestMP1GOC::OnAction_SetDebugScanObject(CStateManager& mgr, const CScriptMsg& msg,
                                                         const SLdrObjectIdActionPayload& payload) {}

void CPointOfInterestMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPointOfInterestMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrPointOfInterestMP1& from = Properties< SLdrPointOfInterestMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_PointOfInterest), EntityGOC()->Placement().mTransform,
                  NTypedefToMP1Type::SLdrScannable_MP1TypedefToScannableParametersMP1(from.mScannable),
                  from.mPointSize);
}

COMPONENT_CONSTRUCT(CPointOfInterestMP1GOC)
COMPONENT_SIZE(CPointOfInterestMP1GOC)

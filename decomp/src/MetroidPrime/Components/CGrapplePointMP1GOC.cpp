#include "MetroidPrime/Components/CGrapplePointMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGrappleParametersMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGrapplePointMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CGrapplePointMP1GOC, 0xeb82e3b)

CGrapplePointMP1GOC::CGrapplePointMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CGrapplePointMP1GOC::~CGrapplePointMP1GOC() {}

COMPONENT_TYPE_SOURCE(CGrapplePointMP1GOC, 0xeb82e3b)

void CGrapplePointMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x636ffe02:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xa3bd5700:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xe49857e2:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CGrapplePointMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x636ffe02};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xe49857e2};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xa3bd5700};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CGrapplePointMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                         bool b) const {
  switch (action.mValue) {
  case 0x636ffe02:
    return kSM_Activate;
  case 0xa3bd5700:
    return kSM_ToggleActive;
  case 0xe49857e2:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CGrapplePointMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x4b772009};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x23741fac};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CGrapplePointMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x23741fac:
    return kSS_Inactive;
  case 0x4b772009:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CGrapplePointMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CGrapplePointMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CGrapplePointMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CGrapplePointMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CGrapplePointMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CGrapplePointMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  CTransform4f xf = EntityGOC()->Placement().mTransform;
  const CGrappleParametersMP1 grappleInfo = NTypedefToMP1Type::SLdrGrappleInfo_MP1TypedefToGrappleParametersMP1(
      Properties< SLdrGrapplePointMP1 >().mGrappleInfo);
  if (grappleInfo.GetLockSwingTurn()) {
    xf.MakeUpright();
  }
  mEntity.emplace(CEntityInfoMP1(this, kST_GrapplePoint), xf, grappleInfo);
}

COMPONENT_CONSTRUCT(CGrapplePointMP1GOC)
COMPONENT_SIZE(CGrapplePointMP1GOC)

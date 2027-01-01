#include "MetroidPrime/Components/CSpiderBallAttractionSurfaceMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSpiderBallAttractionSurfaceMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CSpiderBallAttractionSurfaceMP1GOC, 0xd4cd5e63)

CSpiderBallAttractionSurfaceMP1GOC::CSpiderBallAttractionSurfaceMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CSpiderBallAttractionSurfaceMP1GOC::~CSpiderBallAttractionSurfaceMP1GOC() {}

COMPONENT_TYPE_SOURCE(CSpiderBallAttractionSurfaceMP1GOC, 0xd4cd5e63)

void CSpiderBallAttractionSurfaceMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x7507f655:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x922b36d2:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xbcf2addc:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CSpiderBallAttractionSurfaceMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x922b36d2};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x7507f655};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xbcf2addc};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CSpiderBallAttractionSurfaceMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x7507f655:
    return kSM_Deactivate;
  case 0x922b36d2:
    return kSM_Activate;
  case 0xbcf2addc:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CSpiderBallAttractionSurfaceMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x8799c7a};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x9ce0c8ff};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CSpiderBallAttractionSurfaceMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x8799c7a:
    return kSS_Active;
  case 0x9ce0c8ff:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CSpiderBallAttractionSurfaceMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CSpiderBallAttractionSurfaceMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CSpiderBallAttractionSurfaceMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpiderBallAttractionSurfaceMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpiderBallAttractionSurfaceMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpiderBallAttractionSurfaceMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CEntityGOC& entity = *EntityGOC();
  mEntity.emplace(CEntityInfoMP1(this, kST_SpiderBallAttractionSurface), entity.Placement().mTransform,
                  entity.Placement().mScale);
}

COMPONENT_CONSTRUCT(CSpiderBallAttractionSurfaceMP1GOC)
COMPONENT_SIZE(CSpiderBallAttractionSurfaceMP1GOC)

#include "MetroidPrime/Components/CFreeCameraMP1GOC.hpp"

#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFreeCameraMP1.hpp"

MP1GOC_PROPERTIES(CFreeCameraMP1GOC, SLdrFreeCameraMP1);

COMPONENT_CASTS_SOURCE(CFreeCameraMP1GOC, 0x4e9f22e)

CFreeCameraMP1GOC::CFreeCameraMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CFreeCameraMP1GOC::~CFreeCameraMP1GOC() {}

COMPONENT_TYPE_SOURCE(CFreeCameraMP1GOC, 0x4e9f22e)

void CFreeCameraMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CFreeCameraMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CFreeCameraMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CFreeCameraMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CFreeCameraMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CFreeCameraMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CFreeCameraMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CFreeCameraMP1GOC::CreateGlobalFreeCameraGameObject(CStateManager& mgr, const CTransform4f& xf) {
  NUtilMP1GOC::CreateGlobalGameObject< CFreeCameraMP1GOC >(mgr, xf);
}

void CFreeCameraMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  GameLogicMP1(mgr).GetCameraManager()->ClearFreeCamera();
}

void CFreeCameraMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
}

COMPONENT_CONSTRUCT(CFreeCameraMP1GOC)
COMPONENT_SIZE(CFreeCameraMP1GOC)

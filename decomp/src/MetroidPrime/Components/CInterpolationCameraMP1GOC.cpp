#include "MetroidPrime/Components/CInterpolationCameraMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrInterpolationCameraMP1.hpp"

MP1GOC_PROPERTIES(CInterpolationCameraMP1GOC, SLdrInterpolationCameraMP1);

COMPONENT_CASTS_SOURCE(CInterpolationCameraMP1GOC, 0xe44d80f3)

CInterpolationCameraMP1GOC::CInterpolationCameraMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CInterpolationCameraMP1GOC::~CInterpolationCameraMP1GOC() {}

COMPONENT_TYPE_SOURCE(CInterpolationCameraMP1GOC, 0xe44d80f3)

void CInterpolationCameraMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CInterpolationCameraMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CInterpolationCameraMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CInterpolationCameraMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CInterpolationCameraMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CInterpolationCameraMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CInterpolationCameraMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CInterpolationCameraMP1GOC::CreateGlobalInterpolationCameraGameObject(CStateManager& mgr, const CTransform4f& xf) {
  NUtilMP1GOC::CreateGlobalGameObject< CInterpolationCameraMP1GOC >(mgr, xf);
}

void CInterpolationCameraMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  GameLogicMP1(mgr).GetCameraManager()->SetInterpolationCamera(nullptr);
  SetEntityMP1(nullptr);
}

void CInterpolationCameraMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  CCameraManagerMP1& cameras = *GameLogicMP1(mgr).GetCameraManager();
  mEntity.emplace(CEntityInfoMP1(this, EScriptObjectType(0xffff)), EntityGOC()->Placement().mTransform,
                  cameras.GetDefaultNearClipDistance(), cameras.GetDefaultFarClipDistance());
  cameras.SetInterpolationCamera(&*mEntity);
}

COMPONENT_CONSTRUCT(CInterpolationCameraMP1GOC)
COMPONENT_SIZE(CInterpolationCameraMP1GOC)

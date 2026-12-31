#include "MetroidPrime/Components/CFirstPersonCameraMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFirstPersonCameraMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"

MP1GOC_PROPERTIES(CFirstPersonCameraMP1GOC, SLdrFirstPersonCameraMP1);

COMPONENT_CASTS_SOURCE(CFirstPersonCameraMP1GOC, 0x1fab791d)

CFirstPersonCameraMP1GOC::CFirstPersonCameraMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CFirstPersonCameraMP1GOC::~CFirstPersonCameraMP1GOC() {}

COMPONENT_TYPE_SOURCE(CFirstPersonCameraMP1GOC, 0x1fab791d)

void CFirstPersonCameraMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CFirstPersonCameraMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CFirstPersonCameraMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                   bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CFirstPersonCameraMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                              bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CFirstPersonCameraMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CFirstPersonCameraMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CFirstPersonCameraMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CFirstPersonCameraMP1GOC::CreateGlobalFirstPersonCameraGameObject(CStateManager& mgr, const CTransform4f& xf) {
  NUtilMP1GOC::CreateGlobalGameObject< CFirstPersonCameraMP1GOC >(mgr, xf);
}

void CFirstPersonCameraMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  GameLogicMP1(mgr).GetCameraManager()->SetFirstPersonCamera(nullptr);
  SetEntityMP1(nullptr);
}

void CFirstPersonCameraMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const TUniqueId player = logic.GetPlayer()->GetUniqueId();
  CCameraManagerMP1* const cameras = logic.GetCameraManager();
  mEntity.emplace(CEntityInfoMP1(this, kSOT_Unknown), EntityGOC()->Placement().mTransform, player,
                  gpTweakPlayer->GetOrbitCameraSpeed(), CCameraManagerMP1::GetDefaultFirstPersonVerticalFOV(),
                  CCameraManagerMP1::GetDefaultFirstPersonNearClipDistance(),
                  CCameraManagerMP1::GetDefaultFirstPersonFarClipDistance(),
                  CCameraManagerMP1::GetDefaultAspectRatio());
  cameras->SetFirstPersonCamera(&*mEntity);
}

COMPONENT_CONSTRUCT(CFirstPersonCameraMP1GOC)
COMPONENT_SIZE(CFirstPersonCameraMP1GOC)

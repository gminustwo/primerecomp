#include "MetroidPrime/Components/CBallCameraMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBallCameraMP1.hpp"

MP1GOC_PROPERTIES(CBallCameraMP1GOC, SLdrBallCameraMP1);

COMPONENT_CASTS_SOURCE(CBallCameraMP1GOC, 0x76a6385f)

CBallCameraMP1GOC::CBallCameraMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CBallCameraMP1GOC::~CBallCameraMP1GOC() {}

COMPONENT_TYPE_SOURCE(CBallCameraMP1GOC, 0x76a6385f)

void CBallCameraMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CBallCameraMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CBallCameraMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CBallCameraMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CBallCameraMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CBallCameraMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CBallCameraMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CBallCameraMP1GOC::CreateGlobalBallCameraGameObject(CStateManager& mgr, const CTransform4f& xf) {
  NUtilMP1GOC::CreateGlobalGameObject< CBallCameraMP1GOC >(mgr, xf);
}

void CBallCameraMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CStateManagerGameLogicMP1& game = *static_cast< CStateManagerGameLogicMP1* >(mgr.GameLogic());
  CCameraManagerMP1* const cameras = game.GetCameraManager();
  mEntity.emplace(CEntityInfoMP1(this, kSOT_Unknown), game.GetPlayer()->GetUniqueId(),
                  EntityGOC()->Placement().mTransform, CCameraManagerMP1::GetDefaultThirdPersonVerticalFOV(),
                  cameras->GetDefaultNearClipDistance(), cameras->GetDefaultFarClipDistance(),
                  CCameraManagerMP1::GetDefaultAspectRatio());
  cameras->SetBallCamera(&*mEntity);
}

void CBallCameraMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  static_cast< CStateManagerGameLogicMP1* >(mgr.GameLogic())->GetCameraManager()->SetBallCamera(nullptr);
  SetEntityMP1(nullptr);
}

COMPONENT_CONSTRUCT(CBallCameraMP1GOC)
COMPONENT_SIZE(CBallCameraMP1GOC)

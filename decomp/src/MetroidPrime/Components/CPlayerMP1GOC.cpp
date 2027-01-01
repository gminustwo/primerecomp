#include "MetroidPrime/Components/CPlayerMP1GOC.hpp"

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlayerMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerResMP1.hpp"

MP1GOC_PROPERTIES(CPlayerMP1GOC, SLdrPlayerMP1);

COMPONENT_CASTS_SOURCE(CPlayerMP1GOC, 0x99ea4919)

CPlayerMP1GOC::CPlayerMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CPlayerMP1GOC::~CPlayerMP1GOC() {}

COMPONENT_TYPE_SOURCE(CPlayerMP1GOC, 0x99ea4919)

void CPlayerMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CPlayerMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CPlayerMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CPlayerMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CPlayerMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CPlayerMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CPlayerMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CPlayerMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (CPlayerMP1* const player = logic.GetPlayer()) {
    player->VisorSteamShip1().Deactivate(mgr);
  }
  logic.SetPlayer(nullptr);
  mEntity.clear();
  SetEntityMP1(nullptr);
  if (EntityGOC() == mgr.GameData()->GetPlayer()) {
    mgr.GameData()->SetPlayer(nullptr);
  }
}

void CPlayerMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const float halfExtent = gpTweakPlayer->GetPlayerXYHalfExtent();
  const float height = gpTweakPlayer->GetPlayerHeight();
  const float stepUp = gpTweakPlayer->GetStepUpHeight();
  const float stepDown = gpTweakPlayer->GetStepDownHeight();
  const float ballRadius = gpTweakPlayer->GetPlayerBallHalfExtent();
  const CAABox box(CVector3f(-halfExtent, 0.f, -halfExtent), CVector3f(halfExtent, height, halfExtent));
  mEntity.emplace(mgr, CEntityInfoMP1(this, EScriptObjectType(0xffff)), EntityGOC()->Placement().mTransform, box,
                  gpTweakPlayerRes->GetBallTransitionANCSId(), CVector3f(1.65f, 1.65f, 1.65f), 200.f, stepUp, stepDown,
                  ballRadius, CMaterialListMP1(kMT_Player, kMT_Solid, kMT_GroundCollider, kMT_CameraPassthrough));
  GameLogicMP1(mgr).SetPlayer(&*mEntity);
}

void CPlayerMP1GOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  IMP1EntityBaseGOC::EntityLoaded(mgr, info);
  mgr.GameData()->SetPlayer(EntityGOC());
}

COMPONENT_CONSTRUCT(CPlayerMP1GOC)
COMPONENT_SIZE(CPlayerMP1GOC)

void CPlayerMP1GOC::CreateGlobalPlayerGameObject(CStateManager& mgr) {
  NUtilMP1GOC::CreateGlobalGameObjectAt< CPlayerMP1GOC >(mgr, [] {
    const CVector3f position = CVector3f::skZeroVector;
    const CVector3f up = CVector3f::skUpVector;
    return CTransform4f(CQuaternion::AxisAngle(CUnitVector3f(up.GetX(), up.GetY(), up.GetZ()),
                                               CRelAngle::FromRadians(2.261947f)) // 129.6 degrees
                            .BuildTransform(),
                        position);
  });
}

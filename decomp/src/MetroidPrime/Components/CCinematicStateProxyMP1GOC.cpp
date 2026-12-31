#include "MetroidPrime/Components/CCinematicStateProxyMP1GOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skInCinematic = {0xd8a8bcf2};
static const NScriptMsg::EScriptEvent skNotInCinematic = {0xb694c759};
static const NScriptMsg::EScriptEvent skCinematicStarted = {0x8841b746};
static const NScriptMsg::EScriptEvent skCinematicEnded = {0xdd660d34};

COMPONENT_CASTS_SOURCE(CCinematicStateProxyMP1GOC, 0x14d107fe)

CCinematicStateProxyMP1GOC::CCinematicStateProxyMP1GOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CCinematicStateProxyMP1GOC, 0x14d107fe)

COMPONENT_INTERFACE_SOURCE(CCinematicStateProxyMP1GOC, 0x14d107fe)

void CCinematicStateProxyMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x73c2e41c:
    OnAction_QueryCurrentState(mgr, msg);
    break;
  }
}

void CCinematicStateProxyMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

CCinematicStateProxyMP1GOC::~CCinematicStateProxyMP1GOC() {}

void CCinematicStateProxyMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mCinematicStartedSlot.reset();
  mCinematicEndedSlot.reset();
}

static inline CCameraManagerMP1& CameraManagerOf(const CStateManager& mgr) {
  return *static_cast< const CStateManagerGameLogicMP1* >(mgr.GameLogic())->GetCameraManager();
}

void CCinematicStateProxyMP1GOC::OnAction_QueryCurrentState(CStateManager& mgr, const CScriptMsg& msg) {
  QueueScriptMsgs(CameraManagerOf(mgr).IsInCinematicCamera() ? skInCinematic : skNotInCinematic, mgr);
}

void CCinematicStateProxyMP1GOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  CCameraManagerMP1& cameras = CameraManagerOf(mgr);
  mCinematicStartedSlot = cameras.ConnectCinematicStartedCallback(
      TFunctorR< void, CStateManager& >(this, &CCinematicStateProxyMP1GOC::OnCinematicStarted));
  mCinematicEndedSlot = cameras.ConnectCinematicEndedCallback(
      TFunctorR< void, CStateManager& >(this, &CCinematicStateProxyMP1GOC::OnCinematicEnded));
}

void CCinematicStateProxyMP1GOC::OnCinematicStarted(CStateManager& mgr) {
  if (IsReallyActive()) {
    QueueScriptMsgs(skCinematicStarted, mgr);
  }
}

void CCinematicStateProxyMP1GOC::OnCinematicEnded(CStateManager& mgr) {
  if (IsReallyActive()) {
    QueueScriptMsgs(skCinematicEnded, mgr);
  }
}

COMPONENT_CONSTRUCT(CCinematicStateProxyMP1GOC)
COMPONENT_SIZE(CCinematicStateProxyMP1GOC)

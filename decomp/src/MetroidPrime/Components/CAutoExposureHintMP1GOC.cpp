#include "MetroidPrime/Components/CAutoExposureHintMP1GOC.hpp"

#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Components/CAutoExposureHintGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_NormalHint = {0x4ff221ac};
static const NScriptMsg::EScriptLink skSL_ThermalHint = {0x9ea1739d};

COMPONENT_CASTS_SOURCE(CAutoExposureHintMP1GOC, 0x451c85b6)

COMPONENT_TYPE_SOURCE(CAutoExposureHintMP1GOC, 0x451c85b6)

COMPONENT_INTERFACE_SOURCE(CAutoExposureHintMP1GOC, 0x451c85b6)

void CAutoExposureHintMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x42bf23f4:
    OnAction_CombinedRequestOff(mgr, msg);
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
  case 0xf7ecf815:
    OnAction_CombinedRequestOn(mgr, msg);
    break;
  }
}

CAutoExposureHintMP1GOC::CAutoExposureHintMP1GOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mNormalHint(kInvalidUniqueId)
, mThermalHint(kInvalidUniqueId)
, mUnmorphed(true)
, mThermalVisor(false)
, mInCinematic(false)
, mShowsNormal(true) {}

CAutoExposureHintMP1GOC::~CAutoExposureHintMP1GOC() {}

static inline CAutoExposureHintGOC* HintById(CStateManager& mgr, TUniqueId id) {
  return CAutoExposureHintGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
}

void CAutoExposureHintMP1GOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  mNormalHint = FindLinkedObject(mgr.GetObjectManager(), skSL_NormalHint);
  mThermalHint = FindLinkedObject(mgr.GetObjectManager(), skSL_ThermalHint);
  CStateManagerGameLogicMP1& game = *static_cast< CStateManagerGameLogicMP1* >(mgr.GameLogic());
  if (CAutoExposureHintGOC* const hint = HintById(mgr, game.IsThermalFlagSet() ? mThermalHint : mNormalHint)) {
    hint->SetExternallyDisabled(mgr, true, NPostFXManager::kTT_Immediate);
  }
  mActiveVisorChangedSlot =
      game.PlayerState()->ConnectActiveVisorChangedCallback({this, &CAutoExposureHintMP1GOC::ActiveVisorChanged});
  mMorphBallStateSlot =
      game.GetPlayer()->ConnectEnteredMorphBallStateCallback({this, &CAutoExposureHintMP1GOC::EnteredMorphBallState});
  mCinematicStartedSlot = game.GetCameraManager()->ConnectCinematicStartedCallback(
      TFunctorR< void, CStateManager& >(this, &CAutoExposureHintMP1GOC::CinematicStarted));
  mCinematicEndedSlot = game.GetCameraManager()->ConnectCinematicEndedCallback(
      TFunctorR< void, CStateManager& >(this, &CAutoExposureHintMP1GOC::CinematicEnded));
  mUnmorphed = game.GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed;
  mThermalVisor = game.GetPlayerState()->GetTransitioningVisor() == CPlayerStateMP1::kPV_Thermal;
  mInCinematic = game.GetCameraManager()->IsInCinematicCamera();
  if (IsReallyActive()) {
    UpdateExposures(mgr);
  }
}

void CAutoExposureHintMP1GOC::ActiveVisorChanged(CStateManager& mgr, const CPlayerStateMP1::EPlayerVisorMP1 visor) {
  mThermalVisor = visor == CPlayerStateMP1::kPV_Thermal;
  if (IsReallyActive()) {
    UpdateExposures(mgr);
  }
}

void CAutoExposureHintMP1GOC::EnteredMorphBallState(CStateManager& mgr,
                                                    const CPlayerMP1::EPlayerMorphBallStateMP1 state) {
  mUnmorphed = state == CPlayerMP1::kMS_Unmorphed;
  if (IsReallyActive()) {
    UpdateExposures(mgr);
  }
}

void CAutoExposureHintMP1GOC::CinematicStarted(CStateManager& mgr) {
  mInCinematic = true;
  if (IsReallyActive()) {
    UpdateExposures(mgr);
  }
}

void CAutoExposureHintMP1GOC::CinematicEnded(CStateManager& mgr) {
  mInCinematic = false;
  if (IsReallyActive()) {
    UpdateExposures(mgr);
  }
}

// One hint for the picture in the thermal visor, the other for everything else.
void CAutoExposureHintMP1GOC::UpdateExposures(CStateManager& mgr) {
  const bool showsNormal = !mUnmorphed || !mThermalVisor || mInCinematic;
  if (mShowsNormal != showsNormal) {
    mShowsNormal = showsNormal;
    if (CAutoExposureHintGOC* const hint = HintById(mgr, mNormalHint)) {
      hint->SetExternallyDisabled(mgr, !mShowsNormal, NPostFXManager::kTT_Gradual);
    }
    if (CAutoExposureHintGOC* const hint = HintById(mgr, mThermalHint)) {
      hint->SetExternallyDisabled(mgr, mShowsNormal, NPostFXManager::kTT_Gradual);
    }
  }
}

void CAutoExposureHintMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    UpdateExposures(mgr);
  }
}

void CAutoExposureHintMP1GOC::OnAction_CombinedRequestOn(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (CAutoExposureHintGOC* const hint = HintById(mgr, mNormalHint)) {
      hint->RequestOn(mgr);
    }
    if (CAutoExposureHintGOC* const hint = HintById(mgr, mThermalHint)) {
      hint->RequestOn(mgr);
    }
  }
}

void CAutoExposureHintMP1GOC::OnAction_CombinedRequestOff(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (CAutoExposureHintGOC* const hint = HintById(mgr, mNormalHint)) {
      hint->RequestOff(mgr);
    }
    if (CAutoExposureHintGOC* const hint = HintById(mgr, mThermalHint)) {
      hint->RequestOff(mgr);
    }
  }
}

void CAutoExposureHintMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mActiveVisorChangedSlot.reset();
  mMorphBallStateSlot.reset();
  mCinematicStartedSlot.reset();
  mCinematicEndedSlot.reset();
}

COMPONENT_CONSTRUCT(CAutoExposureHintMP1GOC)
COMPONENT_SIZE(CAutoExposureHintMP1GOC)

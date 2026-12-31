#include "MetroidPrime/Components/CPhaseLooperGOC.hpp"

#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPhaseLooper.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPhaseLooperActionPayload.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Looped = {0x6d1336dc};
static const NScriptMsg::EScriptEvent skSE_Finished = {0xe9b59bbd};
static const NScriptMsg::EScriptLink skSL_Driven = {0x4a88351e};

COMPONENT_CASTS_SOURCE(CPhaseLooperGOC, 0x8ce6e4f6)

COMPONENT_TYPE_SOURCE(CPhaseLooperGOC, 0x8ce6e4f6)

COMPONENT_INTERFACE_SOURCE(CPhaseLooperGOC, 0x8ce6e4f6)

void CPhaseLooperGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x391b75c3:
    OnAction_DEPRECATEDStartOneShot(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x432c6fdf:
    OnAction_HardStop(mgr, msg);
    break;
  case 0x436a61a7:
    OnAction_FinishLooping(mgr, msg);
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
  case 0x5a76897b:
    OnAction_DEPRECATEDStartLooping(mgr, msg);
    break;
  case 0xe147d2f1:
    OnAction_Start(mgr, msg, PayloadOf< SLdrPhaseLooperActionPayload >(msg));
    break;
  }
}

void CPhaseLooperGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

CPhaseLooperGOC::CPhaseLooperGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CPhaseLooperGOC::Think)
, mRunning(false)
, mLooping(false)
, mPhase(0.f)
, mOriginator(kInvalidUniqueId)
, mLoopStart(0.f)
, mLoopEnd(1.f)
, mRate(1.f)
, mIndex(-1) {}

CPhaseLooperGOC::~CPhaseLooperGOC() {}

void CPhaseLooperGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (mRunning) {
    const bool active = IsReallyActive();
    mThinkSlot.SetActive(active);
    mDriver.SetUseExternalTimeOnCachedEntries(mgr, *this, active, mIndex, Properties< SLdrPhaseLooper >().x8_);
  }
}

void CPhaseLooperGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  mRunning = false;
  mLooping = false;
  mDriver.SetUseExternalTimeOnCachedEntries(mgr, *this, false, mIndex, Properties< SLdrPhaseLooper >().x8_);
}

void CPhaseLooperGOC::OnAction_DEPRECATEDStartOneShot(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mOriginator = msg.GetOriginator();
    mRate = 1.f;
    mIndex = -1;
    mLooping = false;
    StartDrivingPhase(mgr);
  }
}

void CPhaseLooperGOC::OnAction_DEPRECATEDStartLooping(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mOriginator = msg.GetOriginator();
    mIndex = -1;
    mLoopStart = AsReal(Properties< SLdrPhaseLooper >().x30_);
    mLoopEnd = Properties< SLdrPhaseLooper >().x34_;
    mRate = 1.f;
    mLooping = true;
    StartDrivingPhase(mgr);
  }
}

void CPhaseLooperGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg,
                                     const SLdrPhaseLooperActionPayload& payload) {
  if (IsReallyActive()) {
    mOriginator = msg.GetOriginator();
    mIndex = payload.x14_;
    mLoopStart = AsReal(payload.x8_);
    mLoopEnd = payload.xc_;
    mRate = payload.x10_;
    mLooping = !payload.x18_;
    StartDrivingPhase(mgr);
  }
}

void CPhaseLooperGOC::OnAction_FinishLooping(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mLooping = false;
  }
}

void CPhaseLooperGOC::OnAction_HardStop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    StopDrivingPhase(mgr);
  }
}

void CPhaseLooperGOC::Think(CStateManager& mgr, float dt) {
  mDriver.SetPhaseOnCachedEntries(mgr, *this, mPhase, mOriginator, mIndex, Properties< SLdrPhaseLooper >().x8_);
  const float base = Properties< SLdrPhaseLooper >().x38_;
  const float speed = mSpeed.valid() ? *mSpeed : base;
  const float scale = base == 0.f ? 1.f : speed * ReciprocalEstimateF(base);
  mPhase += speed * mRate * dt;
  if (mLooping) {
    if (mPhase >= scale * mLoopEnd) {
      mPhase = scale * mLoopStart;
      QueueScriptMsgs(skSE_Looped, mgr);
    }
  } else if (mPhase > 1.f) {
    StopDrivingPhase(mgr);
    QueueScriptMsgs(skSE_Finished, mgr);
  }
}

void CPhaseLooperGOC::StartDrivingPhase(CStateManager& mgr) {
  mThinkSlot.SetActive(true);
  mRunning = true;
  mPhase = 0.f;
  CachePhaseDrivenObjects(mgr);
}

void CPhaseLooperGOC::StopDrivingPhase(CStateManager& mgr) {
  mThinkSlot.SetActive(false);
  mRunning = false;
  mDriver.SetUseExternalTimeOnCachedEntries(mgr, *this, false, mIndex, Properties< SLdrPhaseLooper >().x8_);
}

void CPhaseLooperGOC::CachePhaseDrivenObjects(CStateManager& mgr) {
  mDriver.ClearCachedEntries();
  mDriver.AddCacheEntriesByLink(mgr, *this, skSL_Driven);
  mDriver.SetUseExternalTimeOnCachedEntries(mgr, *this, IsReallyActive(), mIndex, Properties< SLdrPhaseLooper >().x8_);
  mDriver.ResetCachedEntries(mgr, *this, Properties< SLdrPhaseLooper >().x8_);
}

COMPONENT_CONSTRUCT(CPhaseLooperGOC)
COMPONENT_SIZE(CPhaseLooperGOC)

#include "MetroidPrime/Components/CTimerStopwatchGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NSplineMotionUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSetTimeWithOffsetPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTimerStopwatch.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skPhaseLink = {0xe1b943dd};
static const NScriptMsg::EScriptEvent skSE_PassedTime = {0x7c0c4613};
static const NScriptMsg::EScriptEvent skSE_TimeUp = {0x713e4bfa};

COMPONENT_CASTS_SOURCE(CTimerStopwatchGOC, 0xd81587e0)

COMPONENT_TYPE_SOURCE(CTimerStopwatchGOC, 0xd81587e0)

float CTimerStopwatchGOC::GetTime() const {
  return mTime;
}

inline float CTimerStopwatchGOC::GetPhase() const {
  const float duration = Properties< SLdrTimerStopwatch >().mDuration;
  return duration > 0.f ? CMath::Clamp(0.f, mTime / duration, 1.f) : 1.f;
}

float CTimerStopwatchGOC::GetTimePercentage() const {
  return GetPhase();
}

float CTimerStopwatchGOC::GetTimeRange() const {
  return Properties< SLdrTimerStopwatch >().mDuration;
}

void CTimerStopwatchGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1805da65:
    OnAction_SetToTime(mgr, msg, PayloadOf< SLdrSetTimeWithOffsetPayload >(msg));
    break;
  case 0x3d36dc27:
    OnAction_StopAndReset(mgr, msg);
    break;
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
  case 0x89da3eb9:
    OnAction_SetToInitialTime(mgr, msg);
    break;
  case 0xa5090fd8:
    OnAction_Reset(mgr, msg);
    break;
  case 0xb25f1616:
    OnAction_Start(mgr, msg);
    break;
  case 0xb2d323c5:
    OnAction_SetToZero(mgr, msg);
    break;
  case 0xc53cb3ec:
    OnAction_ResetAndStart(mgr, msg);
    break;
  case 0xfd506519:
    OnAction_Stop(mgr, msg);
    break;
  }
}

inline void CTimerStopwatchGOC::UpdateThinkSlot() {
  mThinkSlot.SetActive(mRunning && IsReallyActive());
}

inline void CTimerStopwatchGOC::Start(const NScriptMsg::SOriginator& originator) {
  mRunning = mTime >= 0.f;
  mOriginator = originator;
}

void CTimerStopwatchGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (mPhaseUtil.get() != nullptr) {
    mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
    mPhaseUtil.reset();
  }
  mThinkSlot.Disconnect();
}

void CTimerStopwatchGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Start(msg.GetOriginator());
    UpdateThinkSlot();
  }
}

void CTimerStopwatchGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mRunning = false;
    UpdateThinkSlot();
  }
}

void CTimerStopwatchGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetupTimer(kS_Reset, mgr, msg.GetOriginator());
  }
}

void CTimerStopwatchGOC::OnAction_StopAndReset(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetupTimer(kS_Reset | kS_Stop, mgr, msg.GetOriginator());
  }
}

void CTimerStopwatchGOC::OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetupTimer(kS_Reset | kS_Start, mgr, msg.GetOriginator());
  }
}

void CTimerStopwatchGOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mRunning) {
    SetTime(0.f, mgr);
  }
}

void CTimerStopwatchGOC::OnAction_SetToInitialTime(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetTime(AsReal(Properties< SLdrTimerStopwatch >().x8_), mgr);
  }
}

void CTimerStopwatchGOC::OnAction_SetToTime(CStateManager& mgr, const CScriptMsg& msg,
                                            const SLdrSetTimeWithOffsetPayload& payload) {
  if (IsReallyActive()) {
    const SLdrTimerStopwatch& properties = Properties< SLdrTimerStopwatch >();
    float duration = properties.mDuration;
    if (!(duration > 0.f)) {
      duration = 3.4028235e+38f;
    }
    SetTime(NSplineMotionUtils::ComputeTimeWithOffset(payload, AsReal(properties.x8_), mTime, duration), mgr);
  }
}

CTimerStopwatchGOC::CTimerStopwatchGOC(SGOComponentInfo& info)
: ITimerGOC(info)
, mThinkSlot(*this, &CTimerStopwatchGOC::Think)
, mTime(0.f)
, mOriginator(info.mUniqueId)
, mRunning(false) {}

CTimerStopwatchGOC::~CTimerStopwatchGOC() {}

void CTimerStopwatchGOC::Think(CStateManager& mgr, float dt) {
  if (!(mTime >= 0.f)) {
    return;
  }
  const SLdrTimerStopwatch& properties = Properties< SLdrTimerStopwatch >();
  float time = mTime + (properties.x15_ ? dt : mgr.TimeDilation()->GetTimeStep());
  const float duration = properties.mDuration;
  if (duration > 0.f && time >= duration) {
    SetTime(duration, mgr);
    switch (Properties< SLdrTimerStopwatch >().mTimerStopwatchEndBehavior) {
    case 0: // it stops
      mRunning = false;
      mThinkSlot.SetActive(false);
      return;
    case 1: // from the start again
      SetTime(0.f, mgr);
      time -= Properties< SLdrTimerStopwatch >().mDuration;
      break;
    case 2: // it goes on
      break;
    default:
      return;
    }
  }
  SetTime(time, mgr);
}

void CTimerStopwatchGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
  SetupTimer(Properties< SLdrTimerStopwatch >().x14_ ? kS_Reset | kS_Start : kS_Reset, mgr, OriginatorOf(*this));
}

void CTimerStopwatchGOC::SetupTimer(uint flags, CStateManager& mgr, const NScriptMsg::SOriginator& originator) {
  if ((flags & kS_Stop) != 0) {
    mRunning = false;
  }
  if ((flags & kS_Reset) != 0) {
    mOriginator = originator;
    SetTime(AsReal(Properties< SLdrTimerStopwatch >().x8_), mgr);
  }
  if ((flags & kS_Start) != 0) {
    Start(originator);
  }
  UpdateThinkSlot();
}

void CTimerStopwatchGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  RebuildPhaseUtil(mgr);
}

void CTimerStopwatchGOC::RebuildPhaseUtil(CStateManager& mgr) {
  if (HasLinkedObject(mgr.GetObjectManager(), skPhaseLink)) {
    if (mPhaseUtil.get() == nullptr) {
      mPhaseUtil.reset(NEW CPhaseDriverUtil());
    }
    mPhaseUtil->ClearCachedEntries();
    mPhaseUtil->AddCacheEntriesByLink(mgr, *this, skPhaseLink);
    if (IsReallyActive()) {
      mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
      mPhaseUtil->ResetCachedEntries(mgr, *this, CPhaseDriverUtil::TTags());
      mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, GetPhase(), OriginatorOf(*this), -1, CPhaseDriverUtil::TTags());
    }
  } else if (mPhaseUtil.get() != nullptr) {
    mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
  }
}

void CTimerStopwatchGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (mPhaseUtil.get() != nullptr) {
    if (IsReallyActive()) {
      mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
      mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, GetPhase(), msg.GetOriginator(), -1, CPhaseDriverUtil::TTags());
    } else {
      mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
    }
  }
  UpdateThinkSlot();
}

void CTimerStopwatchGOC::SetTime(float time, CStateManager& mgr) {
  const float last = mTime;
  mTime = CMath::FastMax(0.f, time);
  if (last < mTime && mRunning) {
    const SConnectionRange connections = GetConnectionRange(skSE_PassedTime, ETypedefInterfaceType(0x72268f18));
    SConnectionRange::const_iterator it = connections.begin();
    const SConnectionRange::const_iterator end = connections.end();
    for (; it != end; ++it) {
      const float at = AsReal(static_cast< const SLdrRealEventCriteria& >(*it->mCriteria).x8_);
      if (last < at && at <= time) {
        QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), mOriginator);
      }
    }
    const float duration = Properties< SLdrTimerStopwatch >().mDuration;
    if (duration <= time && last < duration && duration > 0.f) {
      QueueScriptMsgs(skSE_TimeUp, mgr, mOriginator);
    }
  }
  if (mPhaseUtil.get() != nullptr) {
    mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, GetPhase(), mOriginator, -1, CPhaseDriverUtil::TTags());
  }
}

COMPONENT_CONSTRUCT(CTimerStopwatchGOC)
COMPONENT_SIZE(CTimerStopwatchGOC)

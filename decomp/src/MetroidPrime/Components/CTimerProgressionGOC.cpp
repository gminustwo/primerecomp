#include "MetroidPrime/Components/CTimerProgressionGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CPhaseRelayGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTimerProgression.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skPhaseLink = {0x57c8d3b1};
static const NScriptMsg::EScriptEvent skSE_StartedForward = {0x274be956};
static const NScriptMsg::EScriptEvent skSE_StartedBackward = {0x0c5a448a};
static const NScriptMsg::EScriptEvent skSE_Paused = {0xc85bdd9c};
static const NScriptMsg::EScriptEvent skSE_ReachedStart = {0x9a4e3315};
static const NScriptMsg::EScriptEvent skSE_ReachedEnd = {0xbfc58507};
static const NScriptMsg::EScriptEvent skSE_PassedTime = {0xc265a2fb};
static const NScriptMsg::EScriptEvent skSE_PassedPhase = {0x89c7f248};

static inline bool CloseTo(float a, float b) { return __builtin_fabsf(a - b) < 0.00001f; }

COMPONENT_CASTS_SOURCE(CTimerProgressionGOC, 0xef5e0348)

COMPONENT_TYPE_SOURCE(CTimerProgressionGOC, 0xef5e0348)

void CTimerProgressionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

float CTimerProgressionGOC::GetTime() const {
  return mTime;
}

float CTimerProgressionGOC::GetTimePercentage() const {
  return GetPhase();
}

float CTimerProgressionGOC::GetTimeRange() const {
  return 0.f;
}

void CTimerProgressionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1ade78da:
    OnAction_StartForward(mgr, msg);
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
  case 0x80eb5698:
    OnAction_ResetAndStop(mgr, msg);
    break;
  case 0xa2c79f60:
    OnAction_ResetAndStart(mgr, msg);
    break;
  case 0xb33dfe0e:
    OnAction_StartBackward(mgr, msg);
    break;
  case 0xbf562724:
    OnAction_Pause(mgr, msg);
    break;
  case 0xd7b4fc7c:
    OnAction_SetTime(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  }
}

inline float CTimerProgressionGOC::GetPhase() const {
  return CMath::Clamp(0.f, mTime / Properties< SLdrTimerProgression >().mDuration, 1.f);
}

// Once it has been at the end, it may stay there.
inline bool CTimerProgressionGOC::IsDone() const {
  return Properties< SLdrTimerProgression >().x11_ && CloseTo(GetPhase(), 1.f);
}

void CTimerProgressionGOC::OnAction_StartForward(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && !IsDone()) {
    SetMovementState(mgr, kMS_Forward);
  }
}

void CTimerProgressionGOC::OnAction_StartBackward(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && !IsDone()) {
    SetMovementState(mgr, kMS_Backward);
  }
}

void CTimerProgressionGOC::OnAction_Pause(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetMovementState(mgr, kMS_Paused);
  }
}

void CTimerProgressionGOC::OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime = 0.f;
    mMovementState = kMS_Forward;
    UpdateThinkHandle(mgr);
  }
}

void CTimerProgressionGOC::OnAction_ResetAndStop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime = 0.f;
    mMovementState = kMS_Paused;
    UpdateThinkHandle(mgr);
  }
}

void CTimerProgressionGOC::OnAction_SetTime(CStateManager& mgr, const CScriptMsg& msg,
                                            const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    SetTime(payload.mValue, mgr);
  }
}

CTimerProgressionGOC::CTimerProgressionGOC(SGOComponentInfo& info)
: ITimerGOC(info)
, mThinkSlot(*this, &CTimerProgressionGOC::Think)
, mPhaseRelayId(kInvalidUniqueId)
, mTime(0.f)
, mLastTime(0.f)
, mMovementState(kMS_Paused) {}

CTimerProgressionGOC::~CTimerProgressionGOC() {}

void CTimerProgressionGOC::Think(CStateManager& mgr, float dt) {
  if (mMovementState == kMS_Backward) {
    if (mTime > 0.f) {
      SetTime(mTime - AsReal(Properties< SLdrTimerProgression >().xc_) * dt, mgr);
    }
  } else if (mMovementState == kMS_Forward && mTime < Properties< SLdrTimerProgression >().mDuration) {
    SetTime(mTime + dt, mgr);
    const SLdrTimerProgression& properties = Properties< SLdrTimerProgression >();
    if (CloseTo(mTime, properties.mDuration)) {
      if (properties.x10_) {
        DeactivateWholeObject(*this);
      } else if (properties.x11_) {
        SetMovementState(mgr, kMS_Paused);
      }
    }
  }
  UpdateThinkHandle(mgr);
}

void CTimerProgressionGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  UpdateThinkHandle(mgr);
  mPhaseRelayId = FindLinkedComponent(mgr.GetObjectManager(), skPhaseLink, EComponentInterfaceType(0x25d40ac3));
  if (CPhaseRelayGOC* const relay = GetPhaseRelayGOC(mgr)) {
    relay->SetExternallyDriven(mgr, IPhaseResponderGOC::kED_Yes, CDataEnumValue::Invalid(), -1,
                               rstl::vector< CDataEnumValue, SLdrAllocator >());
  }
}

void CTimerProgressionGOC::UpdateThinkHandle(const CStateManager& mgr) {
  if (IsReallyActive() && !IsDone()) {
    switch (mMovementState) {
    case kMS_Forward:
      mThinkSlot.SetActive(true);
      return;
    case kMS_Backward:
      mThinkSlot.SetActive(mTime > 0.f);
      return;
    case kMS_Paused:
      break;
    default:
      return;
    }
  }
  mThinkSlot.SetActive(false);
}

void CTimerProgressionGOC::SetMovementState(const CStateManager& mgr, EMovementState state) {
  if (mMovementState == state) {
    return;
  }
  mMovementState = state;
  switch (state) {
  case kMS_Backward:
    QueueScriptMsgs(skSE_StartedBackward, mgr);
    break;
  case kMS_Paused:
    QueueScriptMsgs(skSE_Paused, mgr);
    break;
  case kMS_Forward:
    QueueScriptMsgs(skSE_StartedForward, mgr);
    break;
  }
  UpdateThinkHandle(mgr);
}

void CTimerProgressionGOC::SetTime(float time, CStateManager& mgr) {
  mLastTime = mTime;
  mTime = CMath::Clamp(0.f, time, Properties< SLdrTimerProgression >().mDuration);
  CheckSendEvents(mgr);
  if (GetPhaseRelayGOC(mgr) != nullptr) {
    GetPhaseRelayGOC(mgr)->SetPhase(mgr, GetPhase(), OriginatorOf(*this), CDataEnumValue::Invalid(), -1,
                                    rstl::vector< CDataEnumValue, SLdrAllocator >());
  }
}

void CTimerProgressionGOC::CheckSendEvents(CStateManager& mgr) {
  if (CloseTo(mTime, mLastTime)) {
    return;
  }
  const float duration = Properties< SLdrTimerProgression >().mDuration;
  if (mTime >= duration || CloseTo(mTime, duration)) {
    QueueScriptMsgs(skSE_ReachedEnd, mgr);
  } else if (mTime <= 0.f || CloseTo(mTime, 0.f)) {
    QueueScriptMsgs(skSE_ReachedStart, mgr);
  }
  {
    const SConnectionRange connections = GetConnectionRange(skSE_PassedTime, ETypedefInterfaceType(0x72268f18));
    SConnectionRange::const_iterator it = connections.begin();
    const SConnectionRange::const_iterator end = connections.end();
    for (; it != end; ++it) {
      const float at = AsReal(static_cast< const SLdrRealEventCriteria& >(*it->mCriteria).x8_);
      if (CloseTo(mLastTime, at)) {
        continue;
      }
      if (mMovementState == kMS_Backward) {
        if (at <= mLastTime && at >= mTime) {
          QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(),
                                           NScriptMsg::SOriginator(EntityGOC()->GetUniqueId()));
        }
      } else if (mMovementState == kMS_Forward) {
        if (at >= mLastTime && at <= mTime) {
          QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(),
                                           NScriptMsg::SOriginator(EntityGOC()->GetUniqueId()));
        }
      }
    }
  }
  {
    const SConnectionRange connections = GetConnectionRange(skSE_PassedPhase, ETypedefInterfaceType(0x72268f18));
    SConnectionRange::const_iterator it = connections.begin();
    const SConnectionRange::const_iterator end = connections.end();
    for (; it != end; ++it) {
      const float at = AsReal(static_cast< const SLdrRealEventCriteria& >(*it->mCriteria).x8_);
      if (CloseTo(mLastTime, at)) { // the game compares a time with a phase here
        continue;
      }
      const float duration = Properties< SLdrTimerProgression >().mDuration;
      if (mMovementState == kMS_Backward) {
        if (at >= CMath::Clamp(0.f, mTime / duration, 1.f) && at <= CMath::Clamp(0.f, mLastTime / duration, 1.f)) {
          QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(),
                                           NScriptMsg::SOriginator(EntityGOC()->GetUniqueId()));
        }
      } else if (mMovementState == kMS_Forward) {
        if (at >= CMath::Clamp(0.f, mLastTime / duration, 1.f) && at <= CMath::Clamp(0.f, mTime / duration, 1.f)) {
          QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(),
                                           NScriptMsg::SOriginator(EntityGOC()->GetUniqueId()));
        }
      }
    }
  }
}

CPhaseRelayGOC* CTimerProgressionGOC::GetPhaseRelayGOC(const CStateManager& mgr) const {
  return const_cast< CPhaseRelayGOC* >(
      CPhaseRelayGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPhaseRelayId)));
}

void CTimerProgressionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  UpdateThinkHandle(mgr);
}

COMPONENT_CONSTRUCT(CTimerProgressionGOC)
COMPONENT_SIZE(CTimerProgressionGOC)

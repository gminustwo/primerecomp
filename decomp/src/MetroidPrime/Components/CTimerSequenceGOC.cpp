#include "MetroidPrime/Components/CTimerSequenceGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CUniqueIdEnumerator.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTimerSequence.hpp"
#include "libm.h"
#include "rstl/algorithm.hpp"

static const NScriptMsg::EScriptEvent skSE_ReachedEnd = {0xdb32b8c6}; // the name is a guess

COMPONENT_CASTS_SOURCE(CTimerSequenceGOC, 0x46fad23)

COMPONENT_TYPE_SOURCE(CTimerSequenceGOC, 0x46fad23)

void CTimerSequenceGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
}

void CTimerSequenceGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

float CTimerSequenceGOC::GetTime() const {
  return mTime;
}

float CTimerSequenceGOC::GetTimePercentage() const {
  return mTime / Properties< SLdrTimerSequence >().mDuration;
}

float CTimerSequenceGOC::GetTimeRange() const {
  return Properties< SLdrTimerSequence >().mDuration;
}

void CTimerSequenceGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x24d2fd4b:
    OnAction_SetTimeScale(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0x37cfca40:
    OnAction_Reset(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x4527bb62:
    OnAction_SetTime(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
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
  case 0x7f236f59:
    OnAction_Start(mgr, msg);
    break;
  case 0x84b4f938:
    OnAction_StopAndReset(mgr, msg);
    break;
  case 0x927e8920:
    OnAction_ResetTimeScale(mgr, msg);
    break;
  case 0x94b33af7:
    OnAction_ResetAndStart(mgr, msg);
    break;
  case 0xb7724353:
    OnAction_SetTimeAndStart(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0xfdd4ec9c:
    OnAction_Stop(mgr, msg);
    break;
  }
}

namespace {

// What a point on the timeline sets off.
struct STimedConnection {
  uint mConnection;
  float mTime;
  int mOrder; // guess: of those at the same time

  inline bool operator<(const STimedConnection& other) const {
    return mTime < other.mTime || (mTime == other.mTime && mOrder < other.mOrder);
  }
};

} // namespace

inline void CTimerSequenceGOC::Start(const CScriptMsg& msg) {
  mRunning = true;
  mStartMsg = msg;
  mThinkSlot.SetActive(true);
}

void CTimerSequenceGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Start(msg);
  }
}

void CTimerSequenceGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mRunning = false;
    mThinkSlot.SetActive(false);
  }
}

void CTimerSequenceGOC::OnAction_StopAndReset(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mRunning = false;
    mTime = AsReal(Properties< SLdrTimerSequence >().x18_);
    mThinkSlot.SetActive(false);
  }
}

void CTimerSequenceGOC::OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime = AsReal(Properties< SLdrTimerSequence >().x18_);
    Start(msg);
  }
}

void CTimerSequenceGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime = AsReal(Properties< SLdrTimerSequence >().x18_);
  }
}

void CTimerSequenceGOC::OnAction_SetTime(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    mTime = fmodf(payload.mValue, Properties< SLdrTimerSequence >().mDuration);
  }
}

void CTimerSequenceGOC::OnAction_SetTimeAndStart(CStateManager& mgr, const CScriptMsg& msg,
                                                 const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    mTime = fmodf(payload.mValue, Properties< SLdrTimerSequence >().mDuration);
    Start(msg);
  }
}

void CTimerSequenceGOC::OnAction_SetTimeScale(CStateManager& mgr, const CScriptMsg& msg,
                                              const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    mTimeScale = payload.mValue;
  }
}

void CTimerSequenceGOC::OnAction_ResetTimeScale(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTimeScale = Properties< SLdrTimerSequence >().x24_;
  }
}

CTimerSequenceGOC::CTimerSequenceGOC(SGOComponentInfo& info)
: ITimerGOC(info)
, mThinkSlot(*this, &CTimerSequenceGOC::Think)
, mStartMsg(CScriptMsg::Invalid())
, mTime(AsReal(Properties< SLdrTimerSequence >().x18_))
, mTimeScale(Properties< SLdrTimerSequence >().x24_)
, mRunning(Properties< SLdrTimerSequence >().x28_) {}

CTimerSequenceGOC::~CTimerSequenceGOC() {}

void CTimerSequenceGOC::Think(CStateManager& mgr, float dt) {
  if (mRunning && !Properties< SLdrTimerSequence >().x2a_) {
    NewTime(mgr, mTime + mTimeScale * dt);
  }
}

void CTimerSequenceGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  UpdateThinkHandle();
}

void CTimerSequenceGOC::UpdateThinkHandle() {
  mThinkSlot.SetActive(IsReallyActive() && mRunning);
}

void CTimerSequenceGOC::NewTime(CStateManager& mgr, float time) {
  const SLdrTimerSequence& properties = Properties< SLdrTimerSequence >();
  const float last = mTime;
  mTime = time;
  if (properties.mDuration <= time) {
    if (properties.x29_) {
      mTime = AsReal(properties.x20_) + fmodf(time, properties.mDuration);
      SendEventsForTimeRange(mgr, last, Properties< SLdrTimerSequence >().mDuration);
      QueueScriptMsgs(skSE_ReachedEnd, mgr, mStartMsg.GetOriginator());
      SendEventsForTimeRange(mgr, AsReal(Properties< SLdrTimerSequence >().x20_), mTime);
      return;
    }
    mTime = properties.mDuration;
  }
  SendEventsForTimeRange(mgr, last, mTime);
  if (Properties< SLdrTimerSequence >().mDuration <= mTime) {
    QueueScriptMsgs(skSE_ReachedEnd, mgr, mStartMsg.GetOriginator());
    mRunning = false;
    mThinkSlot.SetActive(false);
  }
}

void CTimerSequenceGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  UpdateThinkHandle();
}

void CTimerSequenceGOC::SetTime(float time, CStateManager& mgr) {
  mTime = fmodf(time, Properties< SLdrTimerSequence >().mDuration);
}

void CTimerSequenceGOC::ReceiveExternalTime(CStateManager& mgr, float time) {
  NewTime(mgr, time);
}

void CTimerSequenceGOC::SendEventsForTimeRange(CStateManager& mgr, float from, float to) {
  const rstl::vector< CTimelineItem >& items = Properties< SLdrTimerSequence >().mTimeline.GetItems();
  // Room for two of each row; more than that in one go are dropped.
  const int most = items.size() * 2;
  STimedConnection* const timed =
      static_cast< STimedConnection* >(__builtin_alloca(int(most * sizeof(STimedConnection))));
  int count = 0;
  for (const CTimelineItem& item : items) {
    for (const CTimelineEvent& event : item.GetEvents()) {
      const float time = event.GetTime();
      if (!(time >= from)) {
        continue;
      }
      if (!(time < to)) {
        // The very end counts, too.
        const float duration = Properties< SLdrTimerSequence >().mDuration;
        if (!(duration <= to && __builtin_fabsf(time - duration) < 0.00001f)) {
          continue;
        }
      }
      if (count != most) {
        const STimedConnection connection = {item.GetId(), time, event.GetOrder()};
        timed[count++] = connection;
      }
    }
  }
  if (count == 0) {
    return;
  }
  rstl::sort(timed, timed + count);
  const CStateManagerObject& objects = mgr.GetObjectManager();
  for (int i = 0; i < count; ++i) {
    const SConnection& connection = GetConnections()[int(timed[i].mConnection)];
    if (connection.mSend) {
      CUniqueIdEnumerator ids = objects.GetUniqueIdListForConnection(connection.mTarget);
      CGameArea* const area = EntityGOC()->GetArea();
      while (ids.HasNext()) {
        const TUniqueId id = ids.GetNext();
        area->QueueScriptMsg(CScriptMsg::CreateWithOriginator(connection.mAction, GetUniqueId(), id,
                                                              mStartMsg.GetOriginator(), connection.mPayload,
                                                              connection.mEvent));
      }
    }
  }
}

COMPONENT_CONSTRUCT(CTimerSequenceGOC)
COMPONENT_SIZE(CTimerSequenceGOC)

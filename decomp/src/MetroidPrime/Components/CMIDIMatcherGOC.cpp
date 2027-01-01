#include "MetroidPrime/Components/CMIDIMatcherGOC.hpp"

#include "MetroidPrime/CMusicManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CMIDISequenceGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDIMatcher.hpp"
#include "rstl/algorithm.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Sequence = {0xe235d1fa};
static const NScriptMsg::EScriptEvent skSE_PressMatched = {0x1d111dfd};
static const NScriptMsg::EScriptEvent skSE_PressAccurate = {0xcb25e36c};
static const NScriptMsg::EScriptEvent skSE_PressInaccurate = {0x6c772e08};
static const NScriptMsg::EScriptEvent skSE_PressMissed = {0xd7d0fed6};
static const NScriptMsg::EScriptEvent skSE_PressOpened = {0xdf1a7982};
static const NScriptMsg::EScriptEvent skSE_PressClosed = {0x55e76047};
static const NScriptMsg::EScriptEvent skSE_ReleaseMatched = {0x30751fd2};
static const NScriptMsg::EScriptEvent skSE_ReleaseAccurate = {0x47349d2a};
static const NScriptMsg::EScriptEvent skSE_ReleaseInaccurate = {0xa5917399};
static const NScriptMsg::EScriptEvent skSE_ReleaseMissed = {0xc08e9e57};
static const NScriptMsg::EScriptEvent skSE_ReleaseOpened = {0x79926c96};
static const NScriptMsg::EScriptEvent skSE_ReleaseClosed = {0x35a8a608};
static const NScriptMsg::EScriptEvent skSE_BeatMatched = {0xa7a456a5};
static const NScriptMsg::EScriptEvent skSE_BeatAccurate = {0x99ec9aeb};
static const NScriptMsg::EScriptEvent skSE_BeatInaccurate = {0xafcbab61};
static const NScriptMsg::EScriptEvent skSE_BeatMissed = {0xa70961d1};
static const NScriptMsg::EScriptEvent skSE_BeatOpened = {0x44dff90a};
static const NScriptMsg::EScriptEvent skSE_BeatClosed = {0xb2d82900};

COMPONENT_CASTS_SOURCE(CMIDIMatcherGOC, 0x2249de78)

COMPONENT_TYPE_SOURCE(CMIDIMatcherGOC, 0x2249de78)

COMPONENT_INTERFACE_SOURCE(CMIDIMatcherGOC, 0x2249de78)

void CMIDIMatcherGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x3b0b9fa1:
    OnAction_Release(mgr, msg);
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
  case 0xf00233e0:
    OnAction_Press(mgr, msg);
    break;
  }
}

CMIDIMatcherGOC::CMIDIMatcherGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CMIDIMatcherGOC::Think)
, mActive(false)
, mCloseWindows(false)
, mChannel(0)
, mDelay(0.f) {
  mPressWindows.reserve(16);
  mReleaseWindows.reserve(16);
  mBeatWindows.reserve(16);
}

CMIDIMatcherGOC::~CMIDIMatcherGOC() {}

void CMIDIMatcherGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mChannel = Properties< SLdrMIDIMatcher >().x40_;
  CalculateTiming();
  ConnectCallbacks(mgr);
}

void CMIDIMatcherGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  mActive = IsReallyActive();
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(mActive);
}

void CMIDIMatcherGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool wasActive = mActive;
  mActive = IsReallyActive();
  mThinkSlot.SetActive(mActive);
  if (wasActive && !mActive) {
    CloseWindows(mgr, mPressWindows, skSE_PressClosed);
    CloseWindows(mgr, mReleaseWindows, skSE_ReleaseClosed);
    CloseWindows(mgr, mBeatWindows, skSE_BeatClosed);
  }
}

void CMIDIMatcherGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  DetachCallbacks();
}

void CMIDIMatcherGOC::OnAction_Press(CStateManager& mgr, const CScriptMsg& msg) {
  NotifyPressEvent(mgr);
}

void CMIDIMatcherGOC::OnAction_Release(CStateManager& mgr, const CScriptMsg& msg) {
  NotifyReleaseEvent(mgr);
}

void CMIDIMatcherGOC::Think(CStateManager& mgr, float dt) {
  if (mCloseWindows) {
    CloseWindows(mgr, mPressWindows, skSE_PressClosed);
    CloseWindows(mgr, mReleaseWindows, skSE_ReleaseClosed);
    CloseWindows(mgr, mBeatWindows, skSE_BeatClosed);
  }
  mCloseWindows = false;
  UpdateWindows(mgr, mPressWindows, dt, skSE_PressOpened, skSE_PressClosed);
  UpdateWindows(mgr, mReleaseWindows, dt, skSE_ReleaseOpened, skSE_ReleaseClosed);
  UpdateWindows(mgr, mBeatWindows, dt, skSE_BeatOpened, skSE_BeatClosed);
}

inline bool CMIDIMatcherGOC::HasBeats() const {
  return ESequenceRhythm(Properties< SLdrMIDIMatcher >().mSequenceRhythm) != kSR_None;
}

void CMIDIMatcherGOC::CalculateTiming() {
  const SLdrMIDIMatcher& info = Properties< SLdrMIDIMatcher >();
  mDelay = AsReal(info.x4c_);
  if (HasBeats()) {
    mDelay = mDelay < AsReal(info.x60_) ? mDelay : AsReal(info.x60_);
  }
  if (!info.x6c_) {
    mDelay = mDelay < AsReal(info.x54_) ? mDelay : AsReal(info.x54_);
  }
  mPressWindow.SetTiming(AsReal(info.x4c_), info.x50_, mDelay);
  if (HasBeats()) {
    mBeatWindow.SetTiming(AsReal(info.x60_), info.x64_, mDelay);
  }
  if (!info.x6c_) {
    mReleaseWindow.SetTiming(AsReal(info.x54_), info.x58_, mDelay);
  }
  mDelay += AsReal(info.x44_);
}

void CMIDIMatcherGOC::ConnectCallbacks(CStateManager& mgr) {
  const ESequenceRhythm wanted = ESequenceRhythm(Properties< SLdrMIDIMatcher >().mSequenceRhythm);
  const ESequenceRhythm rhythm = wanted == kSR_None ? kSR_FirstBeat : wanted;
  const TUniqueId sequenceId =
      FindLinkedComponent(mgr.GetObjectManager(), skSL_Sequence, EComponentInterfaceType(0x18e10190));
  if (sequenceId == kInvalidUniqueId) {
    CMusicManager& music = *mgr.MusicManager();
    mChannelConnection = music.RegisterMIDIChannelCallback(
        mgr, mDelay, mChannel,
        TFunctorR< void, CStateManager&, const CMIDIEvent& >(this, &CMIDIMatcherGOC::OnMIDIChannelEvent));
    mSystemConnection = music.RegisterMIDISystemCallback(
        mgr, mDelay, rhythm,
        TFunctorR< void, CStateManager&, const CMIDIEvent& >(this, &CMIDIMatcherGOC::OnMIDISystemEvent));
  } else if (CMIDISequenceGOC* const sequence =
                 static_cast< CMIDISequenceGOC* >(mgr.ObjectManager().ComponentById(sequenceId))) {
    mChannelConnection = sequence->RegisterMIDIChannelCallback(
        mgr, mDelay, mChannel,
        TFunctorR< void, CStateManager&, const CMIDIEvent& >(this, &CMIDIMatcherGOC::OnMIDIChannelEvent));
    mSystemConnection = sequence->RegisterMIDISystemCallback(
        mgr, mDelay, rhythm,
        TFunctorR< void, CStateManager&, const CMIDIEvent& >(this, &CMIDIMatcherGOC::OnMIDISystemEvent));
  }
}

void CMIDIMatcherGOC::DetachCallbacks() {
  mChannelConnection.reset();
  mSystemConnection.reset();
}

void CMIDIMatcherGOC::CloseWindows(CStateManager& mgr, rstl::deque< CTimeWindow >& windows,
                                   NScriptMsg::EScriptEvent closed) {
  while (!windows.empty()) {
    if (!(windows.front().mTimeLeft <= 0.f)) {
      QueueScriptMsgs(closed, mgr);
    }
    windows.pop_front();
  }
}

float CMIDIMatcherGOC::NotifyPressEvent(CStateManager& mgr) {
  if (!mActive) {
    return 0.f;
  }
  float accuracy = TestWindows(mgr, mPressWindows, skSE_PressMatched, skSE_PressAccurate, skSE_PressInaccurate,
                               skSE_PressMissed, skSE_PressClosed);
  if (HasBeats()) {
    const float beatAccuracy = TestWindows(mgr, mBeatWindows, skSE_BeatMatched, skSE_BeatAccurate, skSE_BeatInaccurate,
                                           skSE_BeatMissed, skSE_BeatClosed);
    accuracy = accuracy - beatAccuracy >= 0.f ? accuracy : beatAccuracy;
  }
  return accuracy;
}

float CMIDIMatcherGOC::NotifyReleaseEvent(CStateManager& mgr) {
  if (mActive && !Properties< SLdrMIDIMatcher >().x6c_) {
    return TestWindows(mgr, mReleaseWindows, skSE_ReleaseMatched, skSE_ReleaseAccurate, skSE_ReleaseInaccurate,
                       skSE_ReleaseMissed, skSE_ReleaseClosed);
  }
  return 0.f;
}

// How well the open window was hit: 1 is best.
float CMIDIMatcherGOC::TestWindows(CStateManager& mgr, rstl::deque< CTimeWindow >& windows,
                                   NScriptMsg::EScriptEvent matched, NScriptMsg::EScriptEvent accurate,
                                   NScriptMsg::EScriptEvent inaccurate, NScriptMsg::EScriptEvent missed,
                                   NScriptMsg::EScriptEvent closed) {
  rstl::deque< CTimeWindow >::iterator it = windows.begin();
  for (; it != windows.end(); ++it) {
    if (it->IsOpen()) {
      break;
    }
  }
  if (it == windows.end()) {
    QueueScriptMsgs(missed, mgr);
    return 0.f;
  }
  CTimeWindow& window = *it;
  const float timeLeft = window.mTimeLeft;
  const float center = window.mCenter;
  float accuracy = 0.f;
  if (window.IsOpen()) {
    if (timeLeft <= center) {
      accuracy = center > 0.f ? timeLeft / center : 1.f;
    } else if (window.mLength > center) {
      accuracy = (window.mLength - timeLeft) / (window.mLength - center);
    } else {
      accuracy = 1.f;
    }
    window.mTimeLeft = 0.f;
  }
  windows.erase(it, it + 1);
  const SLdrMIDIMatcher& info = Properties< SLdrMIDIMatcher >();
  accuracy = accuracy >= info.x48_ ? 1.f : accuracy / info.x48_;
  if (info.mSpline.GetKnotCount() != 0) {
    // Early is on one side of the curve, late on the other.
    accuracy = Properties< SLdrMIDIMatcher >().mSpline.EvaluateAt(timeLeft <= center ? accuracy : -accuracy, nullptr);
  }
  NotifyPressAccuracy(mgr, accuracy, accurate, inaccurate);
  QueueScriptMsgs(matched, mgr);
  QueueScriptMsgs(closed, mgr);
  return accuracy;
}

void CMIDIMatcherGOC::NotifyPressAccuracy(CStateManager& mgr, float accuracy, NScriptMsg::EScriptEvent accurate,
                                          NScriptMsg::EScriptEvent inaccurate) {
  QueueScriptMsgs(accuracy >= AsReal(Properties< SLdrMIDIMatcher >().x68_) ? accurate : inaccurate, mgr);
}

void CMIDIMatcherGOC::UpdateWindows(CStateManager& mgr, rstl::deque< CTimeWindow >& windows, float dt,
                                    NScriptMsg::EScriptEvent opened, NScriptMsg::EScriptEvent closed) {
  for (CTimeWindow& window : windows) {
    if (window.mTimeLeft > 0.f) {
      if (window.mTimeLeft >= window.mLength) {
        window.mTimeLeft -= dt;
        window.mOpened = true;
        if (window.IsOpen()) {
          QueueScriptMsgs(opened, mgr);
        }
      } else if (window.mTimeLeft < window.mLength) {
        if (!window.mOpened) {
          QueueScriptMsgs(opened, mgr);
        }
        window.mTimeLeft -= dt;
        window.mOpened = true;
        if (window.mTimeLeft <= 0.f) {
          QueueScriptMsgs(closed, mgr);
        }
      }
    }
  }
  windows.erase(rstl::remove_if(windows.begin(), windows.end(),
                                [](const CTimeWindow& window) { return window.mTimeLeft <= 0.f; }),
                windows.end());
}

static inline void Announce(rstl::deque< CMIDIMatcherGOC::CTimeWindow >& windows,
                            const CMIDIMatcherGOC::CTimeWindow& window, float time) {
  windows.reserve(windows.size() + 1);
  windows.push_back(window);
  windows.back().Announce(time);
}

void CMIDIMatcherGOC::OnMIDIChannelEvent(CStateManager& mgr, const CMIDIEvent& event) {
  if (!mActive) {
    return;
  }
  if (event.GetType() == CMIDIEvent::kT_NoteOn) {
    Announce(mPressWindows, mPressWindow, event.GetTime());
  } else if (event.GetType() == CMIDIEvent::kT_NoteOff && !Properties< SLdrMIDIMatcher >().x6c_) {
    Announce(mReleaseWindows, mReleaseWindow, event.GetTime());
  }
}

void CMIDIMatcherGOC::OnMIDISystemEvent(CStateManager& mgr, const CMIDIEvent& event) {
  if (!mActive) {
    return;
  }
  // What 3 and 12 stand for isn't known.
  const int kind = event.GetSystemEvent();
  if (kind == 3 || kind == 12) {
    mCloseWindows = true;
  } else if (kind == kSSE_Rhythm && HasBeats()) {
    Announce(mBeatWindows, mBeatWindow, event.GetTime());
  }
}

COMPONENT_CONSTRUCT(CMIDIMatcherGOC)
COMPONENT_SIZE(CMIDIMatcherGOC)

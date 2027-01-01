#include "MetroidPrime/Components/CPatternMatcherGOC.hpp"

#include "Kyoto/Audio/CAudioMIDISequencer.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatternMatcher.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatternMatcherTokenInputPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "rstl/algorithm.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Missed = {0x6e3b299a};
static const NScriptMsg::EScriptEvent skSE_WrongToken = {0xe57d91c0};
static const NScriptMsg::EScriptEvent skSE_Matched = {0x8fefe29d};
static const NScriptMsg::EScriptEvent skSE_PreviewDone = {0x97bb6782};
static const NScriptMsg::EScriptEvent skSE_MatchingDone = {0xc73ee523};
static const NScriptMsg::EScriptEvent skSE_SequenceMismatched = {0x3330c731};
static const NScriptMsg::EScriptEvent skSE_SequenceMatched = {0x719f8561};
static const NScriptMsg::EScriptEvent skSE_SystemEvent6 = {0xccde214};
// By token, when it is its turn in the preview.
static const NScriptMsg::EScriptEvent skTokenEvents[] = {{0x93d1ca6a}, {0xe15e5b36}, {0xe637f5a2}, {0xea03ef80},
                                                         {0x185b6723}, {0xcec76a90}, {0xfa49735a}, {0xcf3d96fe},
                                                         {0x4b83af65}, {0x2d5ec167}};
static const NScriptMsg::EScriptLink skSL_SwellSoundBanks = {0xb6afbced};
static const NScriptMsg::EScriptLink skSL_Responders = {0x73945628};
static const EComponentInterfaceType skAudioSampleBank = EComponentInterfaceType(0x17982019);
static const NScriptMsg::EScriptAction skSA_ActivateGameObject = {'ACTV'};
static const NScriptMsg::EScriptAction skSA_DeactivateGameObject = {'ICTV'};
static const float skSameTime = 1e-05f;
static const ESequenceSystemEvent skEndOfSequence = ESequenceSystemEvent(3);

// The capacity doubles until there is room for one more.
template < typename Container >
static inline void ReserveOneMore(Container& container) {
  const ulong needed = ulong(long(container.size())) + 1;
  if (uint(container.capacity()) < needed) {
    uint capacity = container.capacity() == 0 ? 1 : uint(container.capacity()) << 1;
    while (capacity < needed) {
      capacity <<= 1;
    }
    container.reserve(capacity);
  }
}

COMPONENT_CASTS_SOURCE(CPatternMatcherGOC, 0xdf279c9b)

COMPONENT_TYPE_SOURCE(CPatternMatcherGOC, 0xdf279c9b)

COMPONENT_INTERFACE_SOURCE(CPatternMatcherGOC, 0xdf279c9b)

void CPatternMatcherGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x814fe39b:
    OnAction_ConsumeNextSequenceElement(mgr, msg);
    break;
  case 0x9e9f7baa:
    OnAction_StartSequencePreviewAndPatternMatching(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0xa7a77315:
    OnAction_StopSequencePreview(mgr, msg);
    break;
  case 0xbcf287b7:
    OnAction_StartSequencePreview(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0xc4b06fe8:
    OnAction_StartPatternMatching(mgr, msg);
    break;
  case 0xcb33187b:
    OnAction_StopPatternMatching(mgr, msg);
    break;
  case 0xd784a7c0:
    OnAction_ProcessToken(mgr, msg, PayloadOf< SLdrPatternMatcherTokenInputPayload >(msg));
    break;
  }
}

void CPatternMatcherGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

CPatternMatcherGOC::CPatternMatcherGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CPatternMatcherGOC::Think)
, mTime(0.f)
, mStartTime(0.f)
, mMatching(false)
, mPreviewing(false)
, mPlayersTurn(false)
, mMatchingDone(false)
, mMismatched(false)
, mMatched(false)
, mSequenceEnded(false)
, mStateManager(nullptr)
, mMIDISequenceId(CObjectId::Invalid())
, mMIDISequence(uint(-1))
, mLastNoteDuration(0.f)
, mNextTrackerId(1)
, mPlayerChannel(uchar(Properties< SLdrPatternMatcher >().x5c_))
, mPlayerWindows(rstl::max_val(0, rstl::min_val(Properties< SLdrPatternMatcher >().x5c_ - 1, 15)))
, mSound(CAudioHandle::NullHandle())
, mGraceTime(0.f)
, mSwellChannel(17)
, mSwellActive(false) {
  for (int i = 0; i < 16; ++i) {
    mWindows.emplace_back();
  }
}

CPatternMatcherGOC::~CPatternMatcherGOC() {}

void CPatternMatcherGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mStateManager = &mgr;
  const SLdrPatternMatcher& props = Properties< SLdrPatternMatcher >();
  mMIDISequenceId = props.x30_;
  BuildSequence();
  if (props.x64_) {
    mWindow.mAfter = props.x54_;
    mWindow.mLength = props.x50_ + props.x54_;
    mWindow.mStart = props.x50_ + props.x54_;
    mWindow.mTimeLeft = 0.f;
  }
}

void CPatternMatcherGOC::BuildSequence() {
  mSequence.clear();
  const TSLdrVector< SLdrPatternMatcherSequenceElement >& elements = Properties< SLdrPatternMatcher >().x8_;
  if (elements.size() == 0) {
    return;
  }
  mSequence.reserve(uint(elements.size()));
  // The first one's time is the first pause, not counted in the others.
  float time = 0.f;
  bool first = true;
  for (const SLdrPatternMatcherSequenceElement& element : elements) {
    const float pause = AsReal(element.x4_);
    const SSequenceElement added = {element.mPatternMatcherTokens, first ? 0.f : time + pause,
                                    SSequenceElement::kS_Open, false};
    mSequence.push_back(added);
    if (!first) {
      time += pause;
    }
    first = false;
  }
}

void CPatternMatcherGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  FindSwellChannel();
  mResponders.FindLinkedResponders(mgr, *this, skSL_Responders);
}

void CPatternMatcherGOC::FindSwellChannel() {
  mSwellChannel = uchar(Properties< SLdrPatternMatcher >().x60_);
}

void CPatternMatcherGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mPreviewing || mMatching) {
      mThinkSlot.SetActive(true);
    }
    if (mMIDISequence != uint(-1)) {
      CAudioMIDISequencer::Resume(mMIDISequence);
    }
  } else {
    mThinkSlot.SetActive(false);
    if (mMIDISequence != uint(-1)) {
      CAudioMIDISequencer::Pause(mMIDISequence);
    }
  }
}

void CPatternMatcherGOC::StopMIDISequence() {
  if (mMIDISequence != uint(-1)) {
    CAudioMIDISequencer::ReleaseSequence(mMIDISequence);
    mMIDISequence = uint(-1);
  }
  mMatching = false;
  mPreviewing = false;
  mMIDIEventSlot.reset();
  mNextTrackerId = 1;
}

void CPatternMatcherGOC::MIDICleanup() {
  for (int i = 0; i < 16; ++i) {
    mWindows[i].forget_all();
  }
  mDelayedEvents.clear();
  mPlayedNotes.clear();
  mSwellNotes.clear();
  mDelayedNoteOns.clear();
  mDelayedNoteOffs.clear();
  mMismatched = false;
}

void CPatternMatcherGOC::StartPreviewingPattern() {
  mPreviewing = true;
  mPlayersTurn = false;
}

void CPatternMatcherGOC::StartMatchingPattern() {
  mMatching = true;
  mMatchingDone = false;
}

void CPatternMatcherGOC::InitializeMIDIWindows(float startTime) {
  const SLdrPatternMatcher& props = Properties< SLdrPatternMatcher >();
  if (props.x64_) {
    mWindow.mAfter = props.x54_;
    mWindow.mLength = props.x50_ + props.x54_;
    mWindow.mStart = props.x54_ - (props.x50_ + startTime >= 0.f ? -props.x50_ : startTime);
    mWindow.mTimeLeft = 0.f;
  }
}

float CPatternMatcherGOC::GetTimeOffset() const {
  const float earliest = -Properties< SLdrPatternMatcher >().x50_;
  return mStartTime < earliest && mStartTime < 0.f ? mStartTime : earliest;
}

void CPatternMatcherGOC::StartSequence(CStateManager& mgr) {
  const SLdrPatternMatcher& props = Properties< SLdrPatternMatcher >();
  mTime = 0.f;
  mGraceTime = 0.f;
  mMismatched = false;
  mMatched = false;
  mSequenceEnded = false;
  if (!props.x64_) {
    if (mPreviewing || props.x65_) {
      mTime += GetTimeOffset();
    }
    for (SSequenceElement& element : mSequence) {
      element.mState = SSequenceElement::kS_Open;
      element.mPreviewed = false;
    }
  } else {
    StopSound();
    mTime += GetTimeOffset();
    ActivateSwellSoundBanks(mgr);
    ActivateMIDISequence();
  }
  mThinkSlot.SetActive(true);
}

void CPatternMatcherGOC::StopSound() {
  if (!(mSound == CAudioHandle::NullHandle())) {
    if (mSound.IsPlaying()) {
      mSound.Stop();
    }
    mSound.SetNull();
  }
}

void CPatternMatcherGOC::ActivateSwellSoundBanks(CStateManager& mgr) {
  mSwellActive = true;
  rstl::vector< TUniqueId > banks;
  FindLinkedComponents(mgr.GetObjectManager(), skSL_SwellSoundBanks, skAudioSampleBank, banks);
  for (const TUniqueId id : banks) {
    if (CGameObjectComponent* const bank = mgr.ObjectManager().ComponentById(id)) {
      bank->EntityGOC()->QueueScriptMsgToGameObject(skSA_ActivateGameObject, rstl::rc_ptr< const SLdrActionPayload >());
    }
  }
}

void CPatternMatcherGOC::DeactivateSwellSoundBanks(CStateManager& mgr) {
  mSwellActive = false;
  rstl::vector< TUniqueId > banks;
  FindLinkedComponents(mgr.GetObjectManager(), skSL_SwellSoundBanks, skAudioSampleBank, banks);
  for (const TUniqueId id : banks) {
    if (CGameObjectComponent* const bank = mgr.ObjectManager().ComponentById(id)) {
      bank->EntityGOC()->QueueScriptMsgToGameObject(skSA_DeactivateGameObject, rstl::rc_ptr< const SLdrActionPayload >());
    }
  }
  for (const SDelayedEvent& note : mSwellNotes) {
    OnMIDIChannelEvent(CMIDIEvent::FromNoteOff(0, note.mEvent.GetNote(), 0.f));
  }
  mSwellNotes.clear();
}

void CPatternMatcherGOC::ActivateMIDISequence() {
  if (mMIDISequenceId == CObjectId::Invalid()) {
    return;
  }
  const CObjectTag tag(CAudioMIDI::ResType(), mMIDISequenceId, EntityGOC()->GetAreaAssetId(), nullptr);
  if (mMIDISequence != uint(-1)) {
    CAudioMIDISequencer::ReleaseSequence(mMIDISequence);
  }
  mMIDISequence = CAudioMIDISequencer::AddSequence(gpResourceStore, tag);
  CAudioMIDISequencer::SetTimeOffset(mMIDISequence, GetTimeOffset());
  CAudioMIDISequencer::SetBeatResolution(mMIDISequence, ESequenceRhythm(4));
  mMIDIEventSlot = CAudioMIDISequencer::ConnectMIDIEvent(
      mMIDISequence, TFunctorR< void, const CMIDIEvent& >(this, &CPatternMatcherGOC::OnMIDIEvent));
  CAudioMIDISequencer::Start(mMIDISequence);
}

void CPatternMatcherGOC::Think(CStateManager& mgr, float dt) {
  const SLdrPatternMatcher& props = Properties< SLdrPatternMatcher >();
  if (0.f < mGraceTime) {
    mGraceTime -= dt;
  }
  if (mMatching || mPreviewing || 0.f < mGraceTime) {
    mTime += dt;
    if (!props.x64_) {
      bool previewDone = true;
      bool matchingDone = true;
      // Elements at the same time are a group: one that was matched and one that wasn't don't go together.
      bool inGroup = false;
      bool anyOpen = false;
      bool anyDone = false;
      for (int i = 0; i < mSequence.size(); ++i) {
        SSequenceElement& element = mSequence[i];
        if (mPreviewing) {
          if (!element.mPreviewed && element.mTime + mStartTime <= mTime) {
            element.mPreviewed = true;
            if (uint(element.mToken) < 10) {
              QueueScriptMsgs(skTokenEvents[element.mToken], mgr);
            }
          }
          if (!element.mPreviewed || mTime < element.mTime) {
            previewDone = false;
          }
        }
        const bool grouped =
            (i != 0 && __builtin_fabsf(element.mTime - mSequence[i - 1].mTime) < skSameTime) ||
            (i < mSequence.size() - 1 && __builtin_fabsf(element.mTime - mSequence[i + 1].mTime) < skSameTime);
        if (grouped) {
          const bool open = element.mState == SSequenceElement::kS_Open;
          anyOpen = (inGroup && anyOpen) || open;
          anyDone = (inGroup && anyDone) || !open;
        }
        if (anyOpen && (grouped || inGroup) && anyDone) {
          PatternMismatch(mgr);
          MismatchGroup(mgr, i - 1);
        }
        inGroup = grouped;
        if (mMatching) {
          if (props.x65_ && element.mState == SSequenceElement::kS_Open && element.mTime + props.x54_ < mTime) {
            element.mState = SSequenceElement::kS_Missed;
            QueueScriptMsgs(skSE_Missed, mgr);
            PatternMismatch(mgr);
          }
          if (element.mState == SSequenceElement::kS_Open || (props.x65_ && mTime <= element.mTime + props.x54_)) {
            matchingDone = false;
          }
        }
      }
      if (mPreviewing && previewDone) {
        mPreviewing = false;
        QueueScriptMsgs(skSE_PreviewDone, mgr);
      }
      if (mMatching && matchingDone) {
        mMatching = false;
        FinishMatching(mgr);
      }
    } else {
      for (int i = 0; i < 16; ++i) {
        UpdateWindows(mgr, mWindows[i], dt);
      }
      for (int i = mDelayedEvents.size() - 1; i >= 0; --i) {
        SDelayedEvent& delayed = mDelayedEvents[i];
        delayed.mDelay -= dt;
        if (delayed.mDelay <= 0.f) {
          switch (delayed.mType) {
          case SDelayedEvent::kT_MIDIEvent:
            PlayDelayedEvent(delayed);
            break;
          case SDelayedEvent::kT_StartMatching:
            StartMatchingPattern();
            break;
          case SDelayedEvent::kT_End:
            StopMIDISequence();
            mGraceTime = props.x54_;
            mSequenceEnded = true;
            break;
          }
          delayed = mDelayedEvents.back();
          mDelayedEvents.pop_back();
        }
      }
      if (0.f <= mTime && props.x40_ != gkInvalidAssetId && mSound == CAudioHandle::NullHandle()) {
        mSound = NEntityUtils::PlaySoundByObjectId(*EntityGOC(), props.x40_, 1.f, 0.f);
      }
    }
  }
  SendEventsFromDelayedNotes(mIncorrectNotes, dt, kNT_Off);
  SendEventsFromDelayedNotes(mDelayedNoteOns, dt, kNT_On);
  SendEventsFromDelayedNotes(mDelayedNoteOffs, dt, kNT_Off);
  if (props.x64_ && mSequenceEnded && !mMatchingDone && mWindows[mPlayerWindows].empty()) {
    FinishMatching(mgr);
  }
  const bool pending = props.x64_ && (!mDelayedEvents.empty() || !mIncorrectNotes.empty() || !mDelayedNoteOns.empty() ||
                                      !mDelayedNoteOffs.empty() || !mWindows.empty() || !mSwellNotes.empty());
  if (!mMatching && !pending && !mPreviewing && mGraceTime <= 0.f) {
    mThinkSlot.SetActive(false);
    if (props.x64_) {
      MIDICleanup();
    }
  }
}

inline void CPatternMatcherGOC::FinishMatching(CStateManager& mgr) {
  mMatchingDone = true;
  QueueScriptMsgs(skSE_MatchingDone, mgr);
  if (!mMismatched && !mMatched) {
    QueueScriptMsgs(skSE_SequenceMatched, mgr);
    mMatched = true;
  }
}

// Swell notes play as long as their sound banks are active. Notes of the player's channel are heard on another one, too.
inline void CPatternMatcherGOC::PlayDelayedEvent(const SDelayedEvent& delayed) {
  const CMIDIEvent& event = delayed.mEvent;
  const CAudioMIDI::SNote note = event.GetNote();
  if (mSwellChannel == note.mChannel && !mSwellActive) {
    return;
  }
  switch (event.GetType()) {
  case CMIDIEvent::kT_NoteOn:
    OnMIDIChannelEvent(event);
    if (mSwellChannel == note.mChannel) {
      ReserveOneMore(mSwellNotes);
      const SDelayedEvent added = {SDelayedEvent::kT_MIDIEvent, 0.f, event};
      mSwellNotes.push_back(added);
    } else if (note.mChannel == Properties< SLdrPatternMatcher >().x5c_) {
      OnMIDIChannelEvent(CMIDIEvent::FromNoteOn(0, OnPlayersOutput(note), 0.f));
    }
    break;
  case CMIDIEvent::kT_NoteOff:
    OnMIDIChannelEvent(event);
    if (mSwellChannel == note.mChannel) {
      for (int i = mSwellNotes.size(); i > 0; --i) {
        if (mSwellNotes[i - 1].mEvent.GetNote().mKey == note.mKey) {
          mSwellNotes[i - 1] = mSwellNotes.back();
          mSwellNotes.pop_back();
        }
      }
    } else if (note.mChannel == Properties< SLdrPatternMatcher >().x5c_) {
      OnMIDIChannelEvent(CMIDIEvent::FromNoteOff(0, OnPlayersOutput(note), 0.f));
    }
    break;
  case CMIDIEvent::kT_CC:
  case CMIDIEvent::kT_Pitch:
  case CMIDIEvent::kT_ProgramChange:
  case CMIDIEvent::kT_AfterTouch:
  case CMIDIEvent::kT_Pressure:
    OnMIDIChannelEvent(event);
    break;
  default:
    break;
  }
}

inline CAudioMIDI::SNote CPatternMatcherGOC::OnPlayersOutput(CAudioMIDI::SNote note) const {
  note.mChannel = uchar(Properties< SLdrPatternMatcher >().x58_);
  return note;
}

inline void CPatternMatcherGOC::AddTracker(rstl::vector< SMIDINoteDurationTracker >& notes, float timeLeft, float start,
                                           const CAudioMIDI::SNote& note) {
  ReserveOneMore(notes);
  const SMIDINoteDurationTracker added = {mNextTrackerId++, timeLeft, start, note};
  notes.push_back(added);
}

inline void CPatternMatcherGOC::Delay(SDelayedEvent::EType type, const CMIDIEvent& event) {
  ReserveOneMore(mDelayedEvents);
  const SDelayedEvent added = {type, -mStartTime, event};
  mDelayedEvents.push_back(added);
}

void CPatternMatcherGOC::UpdateWindows(CStateManager& mgr, rstl::deque< CTimeWindow >& windows, float dt) {
  if (windows.empty()) {
    return;
  }
  for (CTimeWindow& window : windows) {
    if (0.f < window.mTimeLeft) {
      if (window.mTimeLeft >= window.mLength) {
        window.mTimeLeft -= dt;
        window.mOpen = true;
      } else if (window.mTimeLeft < window.mLength) {
        window.mTimeLeft -= dt;
        window.mOpen = true;
        if (window.mTimeLeft <= 0.f && (mMatching || 0.f < mGraceTime)) {
          QueueScriptMsgs(skSE_Missed, mgr);
          PatternMismatch(mgr);
          if (Properties< SLdrPatternMatcher >().x64_) {
            DeactivateSwellSoundBanks(mgr);
          }
        }
      }
    }
  }
  windows.erase(rstl::remove_if(windows.begin(), windows.end(),
                                [](const CTimeWindow& window) { return window.mTimeLeft <= 0.f; }),
                windows.end());
}

void CPatternMatcherGOC::PatternMismatch(CStateManager& mgr) {
  if (!mMismatched) {
    mMismatched = true;
    DeactivateSwellSoundBanks(mgr);
    QueueScriptMsgs(skSE_SequenceMismatched, mgr);
  }
}

void CPatternMatcherGOC::MismatchGroup(CStateManager& mgr, int index) {
  if (index < 0 || index >= mSequence.size()) {
    return;
  }
  const float time = mSequence[index].mTime;
  for (int i = index + 1; i < mSequence.size() && __builtin_fabsf(mSequence[i].mTime - time) < skSameTime; ++i) {
    if (mSequence[i].mState == SSequenceElement::kS_Open) {
      mSequence[i].mState = SSequenceElement::kS_Missed;
      PatternMismatch(mgr);
    }
  }
  for (int i = index; i >= 0 && __builtin_fabsf(mSequence[i].mTime - time) < skSameTime; --i) {
    if (mSequence[i].mState == SSequenceElement::kS_Open) {
      mSequence[i].mState = SSequenceElement::kS_Missed;
      PatternMismatch(mgr);
    }
  }
}

void CPatternMatcherGOC::SendEventsFromDelayedNotes(rstl::vector< SMIDINoteDurationTracker >& notes, float dt,
                                                    ENoteType type) {
  for (rstl::vector< SMIDINoteDurationTracker >::iterator it = notes.begin(); it != notes.end();) {
    it->mTimeLeft -= dt;
    if (!(it->mTimeLeft <= 0.f)) {
      ++it;
    } else {
      OnMIDIChannelEvent(type == kNT_On ? CMIDIEvent::FromNoteOn(0, it->mNote, -it->mTimeLeft)
                                        : CMIDIEvent::FromNoteOff(0, it->mNote, -it->mTimeLeft));
      if (it != notes.end()) {
        *it = notes.back();
        notes.pop_back();
      }
    }
  }
}

bool CPatternMatcherGOC::ProcessTokenForMIDI(CStateManager& mgr) {
  rstl::deque< CTimeWindow >& windows = mWindows[mPlayerWindows];
  for (CTimeWindow& window : windows) {
    if (window.mPlayersTurn && 0.f < window.mTimeLeft && window.mTimeLeft < window.mLength) {
      const CMIDIEvent expected = window.mNote;
      OnMIDIChannelEvent(
          CMIDIEvent::FromNoteOn(expected.GetSequence(), expected.GetNote(), -(window.mTimeLeft - window.mAfter)));
      if (0.f < window.mTimeLeft && window.mTimeLeft < window.mLength) {
        window.mTimeLeft = 0.f;
      }
      QueueScriptMsgs(skSE_Matched, mgr);
      return true;
    }
  }
  if (Properties< SLdrPatternMatcher >().x67_) {
    const CMIDIEvent event = CreateIncorrectNoteOnEvent();
    const CAudioMIDI::SNote note = event.GetNote();
    OnMIDIChannelEvent(event);
    AddTracker(mIncorrectNotes, mLastNoteDuration, 0.f, note);
  }
  return false;
}

// The note played last, or the newest one that is still playing.
CMIDIEvent CPatternMatcherGOC::CreateIncorrectNoteOnEvent() {
  if (mLastNote.mKey != 0) {
    return CMIDIEvent::FromNoteOn(0, mLastNote, 0.f);
  }
  int newest = -1;
  uint newestId = 0;
  for (int i = 0; i < mPlayedNotes.size(); ++i) {
    if (newest == -1 || mPlayedNotes[i].mId > newestId) {
      newest = i;
      newestId = mPlayedNotes[i].mId;
    }
  }
  CAudioMIDI::SNote note;
  if (newest >= 0) {
    note = mPlayedNotes[newest].mNote;
  } else {
    note.mKey = 63;
    note.mVelocity = 0;
    note.mChannel = mPlayerChannel;
    note.mTrack = 0;
  }
  return CMIDIEvent::FromNoteOn(0, note, 0.f);
}

void CPatternMatcherGOC::OnMIDIChannelEvent(const CMIDIEvent& event) {
  if (mStateManager != nullptr) {
    SendMessage(*mStateManager, GetUniqueId(), event);
  }
}

void CPatternMatcherGOC::SendMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) {
  mResponders.BroadcastChannelMessage(mgr, id, event);
}

void CPatternMatcherGOC::OnMIDIEvent(const CMIDIEvent& event) {
  if (!IsReallyActive()) {
    return;
  }
  switch (event.GetType()) {
  case CMIDIEvent::kT_NoteOn:
    OnNoteOn(event);
    break;
  case CMIDIEvent::kT_NoteOff:
    OnNoteOff(event);
    break;
  case CMIDIEvent::kT_CC:
  case CMIDIEvent::kT_Pitch:
  case CMIDIEvent::kT_ProgramChange:
  case CMIDIEvent::kT_AfterTouch:
  case CMIDIEvent::kT_Pressure:
    OnDefaultEvent(event);
    break;
  case CMIDIEvent::kT_System:
    OnSystemEvent(event);
    break;
  default:
    break;
  }
}

void CPatternMatcherGOC::OnNoteOn(const CMIDIEvent& event) {
  const CAudioMIDI::SNote note = event.GetNote();
  if (note.mKey == 0 && mPlayerChannel == note.mChannel) {
    // Key 0 separates the preview from the notes to play.
    if (mPreviewing && !mMatching) {
      mPlayersTurn = true;
      QueueScriptMsgs(skSE_PreviewDone, *mStateManager);
      Delay(SDelayedEvent::kT_StartMatching, event);
    }
  } else {
    if (mPlayerChannel == note.mChannel && mPlayersTurn) {
      rstl::deque< CTimeWindow >& windows = mWindows[note.mChannel - 1];
      ReserveOneMore(windows);
      windows.push_back(mWindow);
      CTimeWindow& window = windows.back();
      window.mNote = CMIDIEvent::FromNoteOn(event.GetSequence(), event.GetNote(), event.GetTime());
      window.mTimeLeft = window.mStart - event.GetTime();
      window.mOpen = false;
      window.mPlayersTurn = mPlayersTurn;
      if (Properties< SLdrPatternMatcher >().x66_) {
        AddTracker(mDelayedNoteOns, -mStartTime, 0.f, OnPlayersOutput(event.GetNote()));
      }
    } else {
      Delay(SDelayedEvent::kT_MIDIEvent, event);
    }
    if (mPreviewing && mPlayerChannel == note.mChannel) {
      QueueScriptMsgs(skTokenEvents[0], *mStateManager);
    }
  }
  if (mPlayerChannel == note.mChannel) {
    AddTracker(mPlayedNotes, 0.f, mStateManager->GameData()->GetRenderTime(), note);
  }
}

void CPatternMatcherGOC::OnNoteOff(const CMIDIEvent& event) {
  const CAudioMIDI::SNote note = event.GetNote();
  const bool own = mPlayerChannel == note.mChannel;
  const bool answering = own && (mMatching || 0.f < mGraceTime);
  if (!answering && !(own && note.mKey == 0)) {
    OnDefaultEvent(event);
  }
  if (!own) {
    return;
  }
  if (answering && Properties< SLdrPatternMatcher >().x66_) {
    AddTracker(mDelayedNoteOffs, -mStartTime, 0.f, OnPlayersOutput(event.GetNote()));
  }
  for (rstl::vector< SMIDINoteDurationTracker >::iterator it = mPlayedNotes.begin(); it != mPlayedNotes.end(); ++it) {
    if (it->mNote.mKey == note.mKey && it->mNote.mChannel == note.mChannel && it->mNote.mTrack == note.mTrack) {
      mLastNoteDuration = mStateManager->GameData()->GetRenderTime() - it->mStart;
      mLastNote = note;
      *it = mPlayedNotes.back();
      mPlayedNotes.pop_back();
      return;
    }
  }
}

void CPatternMatcherGOC::OnSystemEvent(const CMIDIEvent& event) {
  if (!IsReallyActive()) {
    return;
  }
  const ESequenceSystemEvent systemEvent = event.GetSystemEvent();
  if (systemEvent == ESequenceSystemEvent(6)) {
    QueueScriptMsgs(skSE_SystemEvent6, *mStateManager);
  } else if (systemEvent == skEndOfSequence) {
    Delay(SDelayedEvent::kT_End, event);
  }
  mResponders.BroadcastChannelMessage(*mStateManager, GetUniqueId(), event);
}

void CPatternMatcherGOC::OnDefaultEvent(const CMIDIEvent& event) {
  if (mStartTime < 0.f) {
    Delay(SDelayedEvent::kT_MIDIEvent, event);
  } else {
    OnMIDIChannelEvent(event);
  }
}

void CPatternMatcherGOC::AcceptMIDIEvent(CStateManager& mgr, const CMIDIEvent& event, TUniqueId id) {
  if (IsReallyActive() && (mMatching || !(mGraceTime <= 0.f)) && event.GetType() == CMIDIEvent::kT_System &&
      event.GetSystemEvent() == ESequenceSystemEvent(13) && !ProcessTokenForMIDI(mgr)) {
    QueueScriptMsgs(skSE_WrongToken, mgr);
    PatternMismatch(mgr);
  }
}

void CPatternMatcherGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  StopMIDISequence();
  MIDICleanup();
}

void CPatternMatcherGOC::OnAction_StartSequencePreview(CStateManager& mgr, const CScriptMsg& msg,
                                                       const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    StartPreviewingPattern();
    mStartTime = payload.mValue >= 0.f ? 0.f : payload.mValue;
    InitializeMIDIWindows(mStartTime);
    StartSequence(mgr);
  }
}

void CPatternMatcherGOC::OnAction_StartPatternMatching(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    StartMatchingPattern();
    StartSequence(mgr);
  }
}

void CPatternMatcherGOC::OnAction_StartSequencePreviewAndPatternMatching(CStateManager& mgr, const CScriptMsg& msg,
                                                                         const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    StartPreviewingPattern();
    StartMatchingPattern();
    mStartTime = payload.mValue >= 0.f ? 0.f : payload.mValue;
    InitializeMIDIWindows(mStartTime);
    StartSequence(mgr);
  }
}

void CPatternMatcherGOC::OnAction_StopSequencePreview(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (!Properties< SLdrPatternMatcher >().x64_) {
      mPreviewing = false;
      if (!mMatching) {
        mThinkSlot.SetActive(false);
      }
    } else {
      StopMIDISequence();
    }
    StopSound();
  }
}

void CPatternMatcherGOC::OnAction_StopPatternMatching(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (!Properties< SLdrPatternMatcher >().x64_) {
      mMatching = false;
      if (!mPreviewing) {
        mThinkSlot.SetActive(false);
      }
    } else {
      StopMIDISequence();
    }
    StopSound();
    mMismatched = false;
  }
}

void CPatternMatcherGOC::OnAction_ProcessToken(CStateManager& mgr, const CScriptMsg& msg,
                                               const SLdrPatternMatcherTokenInputPayload& payload) {
  if (!IsReallyActive() || (!mMatching && mGraceTime <= 0.f)) {
    return;
  }
  const SLdrPatternMatcher& props = Properties< SLdrPatternMatcher >();
  if (props.x64_) {
    if (ProcessTokenForMIDI(mgr)) {
      return;
    }
  } else {
    // Only those at the time of the first open one count.
    float openTime = -1.f;
    for (SSequenceElement& element : mSequence) {
      if ((0.f <= openTime && openTime < element.mTime) || (props.x65_ && mTime < element.mTime - props.x50_)) {
        break;
      }
      if (element.mState == SSequenceElement::kS_Open) {
        if (openTime < 0.f) {
          openTime = element.mTime;
        }
        if ((!props.x65_ || (element.mTime - props.x50_ <= mTime && mTime <= element.mTime + props.x54_)) &&
            element.mToken == payload.mPatternMatcherTokens) {
          element.mState = SSequenceElement::kS_Matched;
          QueueScriptMsgs(skSE_Matched, mgr);
          return;
        }
      }
    }
  }
  QueueScriptMsgs(skSE_WrongToken, mgr);
  PatternMismatch(mgr);
}

void CPatternMatcherGOC::OnAction_ConsumeNextSequenceElement(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  for (SSequenceElement& element : mSequence) {
    if (element.mState == SSequenceElement::kS_Open) {
      element.mState = SSequenceElement::kS_Missed;
      PatternMismatch(mgr);
      return;
    }
  }
}

COMPONENT_CONSTRUCT(CPatternMatcherGOC)
COMPONENT_SIZE(CPatternMatcherGOC)

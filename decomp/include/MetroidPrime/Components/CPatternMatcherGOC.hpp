#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NMIDIResponderUtil.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatternMatcherTokenInputPayload.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/deque.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrPatternMatcherTokenInputPayload;
struct SLdrRealActionPayload;
class CMIDIEvent;

// Compares what the player does with a sequence of tokens or with a MIDI sequence's notes, in time.
class CPatternMatcherGOC : public CGameObjectComponent {
  enum ENoteType { kNT_On, kNT_Off }; // the names are guesses
  // An element of the sequence. The names in these structures are guesses.
  struct SSequenceElement {
    enum EState { kS_Open, kS_Matched, kS_Missed };

    ELdrPatternMatcherTokens mToken;
    float mTime;
    EState mState;
    bool mPreviewed;
  };
  CHECK_SIZEOF(SSequenceElement, 0x10);
  // The time in which a note has to be played.
  struct CTimeWindow {
    inline CTimeWindow()
    : mLength(0.f)
    , mStart(0.f)
    , mTimeLeft(0.f)
    , mAfter(0.f)
    , mOpen(false), mNote(CMIDIEvent::kT_None) {}

    float mLength;
    float mStart;
    float mTimeLeft;
    float mAfter;
    bool mOpen;
    bool mPlayersTurn;
    CMIDIEvent mNote;
  };
  CHECK_SIZEOF(CTimeWindow, 0x24);
  // Something that happens after some time. mDelay is what is left of it.
  struct SDelayedEvent {
    enum EType { kT_MIDIEvent, kT_StartMatching, kT_End };

    EType mType;
    float mDelay;
    CMIDIEvent mEvent;
  };
  CHECK_SIZEOF(SDelayedEvent, 0x18);
  struct SMIDINoteDurationTracker {
    uint mId;
    float mTimeLeft; // until it is sent on, of those that are delayed
    float mStart;
    CAudioMIDI::SNote mNote;
  };
  CHECK_SIZEOF(SMIDINoteDurationTracker, 0x10);

public:
  COMPONENT_CASTS(CPatternMatcherGOC);

  CPatternMatcherGOC(SGOComponentInfo& info);
  ~CPatternMatcherGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_ProcessToken(CStateManager& mgr, const CScriptMsg& msg,
                             const SLdrPatternMatcherTokenInputPayload& payload);
  void OnAction_StartSequencePreview(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_StopSequencePreview(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartSequencePreviewAndPatternMatching(CStateManager& mgr, const CScriptMsg& msg,
                                                       const SLdrRealActionPayload& payload);
  void OnAction_StartPatternMatching(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StopPatternMatching(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ConsumeNextSequenceElement(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void AcceptMIDIEvent(CStateManager& mgr, const CMIDIEvent& event, TUniqueId id);
  void BuildSequence();
  void FindSwellChannel();
  void StopMIDISequence();
  void MIDICleanup();
  void StartPreviewingPattern();
  void StartMatchingPattern();
  void InitializeMIDIWindows(float startTime);
  float GetTimeOffset() const;
  void StartSequence(CStateManager& mgr);
  void StopSound();
  void ActivateSwellSoundBanks(CStateManager& mgr);
  void DeactivateSwellSoundBanks(CStateManager& mgr);
  void ActivateMIDISequence();
  inline void FinishMatching(CStateManager& mgr);
  inline void PlayDelayedEvent(const SDelayedEvent& delayed);
  inline CAudioMIDI::SNote OnPlayersOutput(CAudioMIDI::SNote note) const;
  inline void AddTracker(rstl::vector< SMIDINoteDurationTracker >& notes, float timeLeft, float start,
                         const CAudioMIDI::SNote& note);
  inline void Delay(SDelayedEvent::EType type, const CMIDIEvent& event);
  void UpdateWindows(CStateManager& mgr, rstl::deque< CTimeWindow >& windows, float dt);
  void PatternMismatch(CStateManager& mgr);
  void MismatchGroup(CStateManager& mgr, int index);
  void SendEventsFromDelayedNotes(rstl::vector< SMIDINoteDurationTracker >& notes, float dt, ENoteType type);
  bool ProcessTokenForMIDI(CStateManager& mgr);
  CMIDIEvent CreateIncorrectNoteOnEvent();
  void OnMIDIChannelEvent(const CMIDIEvent& event);
  void SendMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event);
  void OnMIDIEvent(const CMIDIEvent& event);
  void OnNoteOn(const CMIDIEvent& event);
  void OnNoteOff(const CMIDIEvent& event);
  void OnSystemEvent(const CMIDIEvent& event);
  void OnDefaultEvent(const CMIDIEvent& event);

private:
  TFrameSignal::slot mThinkSlot;
  float mTime;
  float mStartTime; // negative: the time until it starts
  bool mMatching;
  bool mPreviewing;
  bool mPlayersTurn; // the notes from now on are the ones to play
  bool mMatchingDone;
  bool mMismatched;
  bool mMatched;
  bool mSequenceEnded;
  rstl::vector< SSequenceElement > mSequence;
  CStateManager* mStateManager;
  CObjectId mMIDISequenceId;
  uint mMIDISequence;
  rstl::single_ptr< ISlot > mMIDIEventSlot;
  CTimeWindow mWindow;
  rstl::reserved_vector< rstl::deque< CTimeWindow >, 16 > mWindows; // by channel
  rstl::vector< SDelayedEvent > mDelayedEvents;
  rstl::vector< SMIDINoteDurationTracker > mIncorrectNotes;
  rstl::vector< SMIDINoteDurationTracker > mPlayedNotes;
  rstl::vector< SMIDINoteDurationTracker > mDelayedNoteOns;
  rstl::vector< SMIDINoteDurationTracker > mDelayedNoteOffs;
  float mLastNoteDuration;
  uint mNextTrackerId;
  CAudioMIDI::SNote mLastNote;
  uchar mPlayerChannel;
  int mPlayerWindows; // the player's channel in mWindows
  CAudioHandle mSound;
  float mGraceTime;
  rstl::vector< SDelayedEvent > mSwellNotes;
  uchar mSwellChannel;
  bool mSwellActive;
  NMIDIResponderUtil::CResponderList mResponders;
  char x398_[0x28];
};
CHECK_SIZEOF(CPatternMatcherGOC, 0x3c0);

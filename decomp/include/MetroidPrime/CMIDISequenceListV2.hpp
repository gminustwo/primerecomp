#pragma once

#include "Kyoto/Audio/CAudioMIDITimeline.hpp"
#include "Kyoto/Audio/CAudioMIDITimelineSequencer.hpp"
#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/array.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CStateManager;
class IObjectStore;

// A song and those who listen to it, each kind of them with its own delay.
class CMIDISequenceListV2 {
public:
  enum EState { kS_Stopped, kS_Playing }; // the names are guesses

  // The song as it is heard with one delay.
  class CMIDITimelineSequenceInstance : public CAudioMIDITimelineSequencer {
  public:
    typedef TSignalR< void, CStateManager&, const CMIDIEvent& > TEventSignal;
    typedef TFunctorR< void, CStateManager&, const CMIDIEvent& > TEventCallback;

    CMIDITimelineSequenceInstance(float offset, rstl::ncrc_ptr< CAudioMIDITimeline > timeline);
    ~CMIDITimelineSequenceInstance() = default;

    void SetResource(CStateManager& mgr, IObjectStore* store, const CObjectTag& tag);
    void ReleaseResource(CStateManager& mgr);
    void SetLoopMode(ELoopMode mode);
    rstl::single_ptr< ISlot > RegisterMIDIChannelSignal(uint channel, TEventCallback callback); // 0 stands for all of them
    rstl::single_ptr< ISlot > RegisterMIDISystemSignal(ESequenceRhythm rhythm, TEventCallback callback);
    bool HasRegisteredSignals() const;
    CAudioMIDITimeline* GetTimeline() const;
    void StartAtTime(CStateManager& mgr, float time);
    void Stop(CStateManager& mgr);
    void Pause(CStateManager& mgr);
    void RestartAtTime(CStateManager& mgr, float time);
    void AdvanceToTimeline(CStateManager& mgr);
    void OnMIDIEvent(void* mgr, const CMIDIEvent& event);
    void OnMIDIChannelEvent(CStateManager& mgr, const CMIDIEvent& event);
    void OnMIDISystemEvent(CStateManager& mgr, const CMIDIEvent& event);

    // The game inlines these; the names are guesses.
    inline float GetStartTime() const { return mStartTime; }
    inline float GetTime() const { return mTime; }
    inline uint GetPulse() const { return mPulse; }

  private:
    typedef rstl::single_ptr< TEventSignal > TSignalPtr;

    static inline void Send(const TSignalPtr& signal, CStateManager& mgr, const CMIDIEvent& event);
    static inline rstl::single_ptr< ISlot > Connect(TSignalPtr& signal, const TEventCallback& callback);
    static inline bool IsConnected(const TSignalPtr& signal) { return signal.get() != nullptr && signal->HasCallbacks(); }

    TFunctorR< void, void*, const CMIDIEvent& > mCallback;
    ESequenceRhythm mRhythm; // the shortest one the listeners hear of
    bool mPlaying;
    rstl::array< TSignalPtr, 17 > mChannelSignals;
    TSignalPtr mSystemSignal;
  };
  CHECK_SIZEOF(CMIDITimelineSequenceInstance, 0x100);

  CMIDISequenceListV2(int count);

  rstl::single_ptr< ISlot > RegisterMIDIChannelCallback(CStateManager& mgr, float offset, uint channel,
                                                        TFunctorR< void, CStateManager&, const CMIDIEvent& > callback);
  rstl::single_ptr< ISlot > RegisterMIDISystemCallback(CStateManager& mgr, float offset, ESequenceRhythm rhythm,
                                                       TFunctorR< void, CStateManager&, const CMIDIEvent& > callback);
  void InitTimeZeroSequence();
  void CullMIDISequences();
  void Clear();
  void SendEvent(CStateManager& mgr, const CMIDIEvent& event);
  void SendEventWithLastPulse(CStateManager& mgr, const CMIDIEvent& event);
  void SetResource(CStateManager& mgr, IObjectStore* store, const CObjectTag& tag);
  void SetLoopMode(CAudioMIDITimelineSequencer::ELoopMode mode);
  void ReleaseResource(CStateManager& mgr);
  bool PlayingMIDIDData() const;
  float GetTempoFromMIDI(float offset) const;
  CAudioMIDI::CKeySignature GetKeySignature(float offset) const;
  CAudioMIDI::CTimeSignature GetTimeSignature(float offset) const;
  CMIDIEvent GetLastEvent(float offset, uint channel, CMIDIEvent::EType type) const;
  float TimeUntilNextBeat(float offset, ESequenceRhythm rhythm);
  float TimeSinceLastBeat(float offset, ESequenceRhythm rhythm);
  void Start(CStateManager& mgr, ESequenceRhythm rhythm);
  void Stop(CStateManager& mgr, ESequenceRhythm rhythm);
  void Pause(CStateManager& mgr, ESequenceRhythm rhythm);
  void Restart(CStateManager& mgr, ESequenceRhythm rhythm);
  void Advance(CStateManager& mgr);

  // The game inlines these; the names are guesses.
  inline EState GetState() const { return mState; }
  inline CAudioMIDITimeline& Timeline() { return *mTimeline; }
  inline const CObjectTag& GetTag() const { return mTag; }
  inline void SendChannelEvent(CStateManager& mgr, const CMIDIEvent& event);

private:
  CMIDITimelineSequenceInstance* GetTimeDelaySequence(CStateManager& mgr, float offset);
  inline const CMIDITimelineSequenceInstance* FindSequence(float offset) const; // the name is a guess

  CObjectTag mTag;
  rstl::ncrc_ptr< CAudioMIDITimeline > mTimeline;
  rstl::vector< rstl::single_ptr< CMIDITimelineSequenceInstance > > mSequences;
  EState mState;
};
CHECK_SIZEOF(CMIDISequenceListV2, 0x58);

inline void CMIDISequenceListV2::SendChannelEvent(CStateManager& mgr, const CMIDIEvent& event) {
  for (rstl::single_ptr< CMIDITimelineSequenceInstance >& sequence : mSequences) {
    sequence->OnMIDIChannelEvent(mgr, event);
  }
}

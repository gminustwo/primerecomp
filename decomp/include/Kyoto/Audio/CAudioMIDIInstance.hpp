#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/Audio/CMIDIAccumulation.hpp"
#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "Kyoto/CToken.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/array.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAxalVoice;

// A song that plays: it tells its events when their time comes. The time is its own, a voice's or a music channel's.
class CAudioMIDIInstance {
public:
  // The names are guesses.
  enum EPlayState {
    kPS_None = -1,
    kPS_LoadThenStop, // the first two wait for the song
    kPS_LoadThenPlay,
    kPS_Stopped,
    kPS_Playing,
    kPS_Paused,
  };
  // Whose time it follows. The names are guesses.
  enum TimeSource { kTS_Own, kTS_Voice, kTS_MusicChannel };

  // How far the song's messages have been told.
  struct CMIDITrackInstance {
    inline CMIDITrackInstance() : mChannelMessage(0), mMetaMessage(0), mPerformanceMessage(0), mNextPulse(0) {}
    void Rewind();

    int mChannelMessage;
    int mMetaMessage;
    int mPerformanceMessage;
    uint mNextPulse; // where the next message is
  };

  CAudioMIDIInstance();
  explicit CAudioMIDIInstance(const TCachedToken< CAudioMIDI >& midi);
  CAudioMIDIInstance(const CAudioMIDIInstance& other); // but not who listens
  ~CAudioMIDIInstance();

  void ReplaceMIDIResource(const TCachedToken< CAudioMIDI >& midi);
  void ClearMIDIResource();
  void SetDefaultEventHandlers();
  void ClearDefaultHandlers();
  rstl::single_ptr< ISlot > ConnectMIDIEvent(TFunctorR< void, const CMIDIEvent& > callback);
  rstl::single_ptr< ISlot > ConnectMIDIMetaMessage(TFunctorR< void, const CAudioMIDI::CMetaMessage& > callback);
  void NotifyEvent(const CMIDIEvent& event);
  void NotifyMetaMessage(const CAudioMIDI::CMetaMessage& message);
  CMIDIEvent GetLastEvent(uint channel, CMIDIEvent::EType type) const;

  void SetBeatResolution(ESequenceRhythm rhythm); // it only gets finer
  int GetTrackCount() const;
  int GetPulsePerQuarterNote() const;
  int GetPulsesPerBeat(EMIDIStepSize step) const;

  void Start();
  void Stop();
  void StopAllNotes();
  void Reset();
  void Pause();
  void Restart();
  void Resume();
  void Rewind();
  void Step(EMIDIStepSize step);
  void CueTime(float time);
  void CuePulse(uint pulse);
  void AdvanceTime(float dt);

  void SlaveToSound(int id, TimeSource source); // a voice or a music channel
  void Unslave();
  int GetSlavedVoiceId() const;

  // The notes that begin and end from a pulse on, for so long. Only of a song that plays by itself.
  void CollectEvents(uint pulse, float duration, rstl::vector< CMIDIEvent >& events);
  uint FindNextMarkerPulse(uint pulse, CAudioMIDI::CMetaMessage::EType type, const rstl::string& text);
  rstl::string FindNextMarker(uint pulse, CAudioMIDI::CMetaMessage::EType type);
  float TimeUntilNextBeat(ESequenceRhythm rhythm) const;
  float TimeSinceLastBeat(ESequenceRhythm rhythm) const;

  // The game inlines these; the names are guesses.
  inline uint GetId() const { return mId; }
  inline void SetId(uint id) { mId = id; }
  inline EPlayState GetState() const { return mState; }
  inline bool IsLoaded() const { return mState != kPS_LoadThenStop && mState != kPS_LoadThenPlay; }
  inline void SetTimeScale(float scale) { mTimeScale = scale; }
  inline void SetTimeOffset(float offset) { mTimeOffset = offset; }
  inline uint GetLastNotifiedPulse() const { return mLastNotifiedPulse; }

private:
  static const int skDefaultPulsesPerBeat = 96; // without a song

  void SetState(EPlayState state);
  void AdvanceSinglePulse(const CAudioMIDI& midi, float time);
  void JumpToTime(float time, const CAudioMIDI& midi);
  void JumpToPulse(uint pulse, const CAudioMIDI& midi);
  void JumpToVoicePosition();
  // Each gives the pulse of the next message, -1 without one.
  uint HandleChannelMessages(const CAudioMIDI& midi, CMIDITrackInstance& track, float time);
  uint HandlePerformanceMessages(const CAudioMIDI& midi, CMIDITrackInstance& track, float time);
  uint HandleMetaMessages(const CAudioMIDI& midi, CMIDITrackInstance& track);
  void HandleTimeNotifications(const CAudioMIDI& midi, float time);
  void PlayDeltaTime(float dt, const CAudioMIDI& midi);
  float PlayAccumulatedTime(const CAudioMIDI& midi, float time);
  void PlayVoiceSlaved(float dt, const CAudioMIDI& midi, int voiceId);
  void AdvanceVoiceSlaved(float dt, const CAudioMIDI& midi, int voiceId);
  float GetVoiceSyncTime(const CAxalVoice& voice, long sample, float dt);
  uint GetVoiceSyncSample(const CAxalVoice& voice, long sample, float dt);

  // Null until it is loaded. The game inlines the rest; the names are guesses.
  inline const CAudioMIDI* GetMIDI() const { return mMIDI.valid() ? mMIDI->TryCache() : nullptr; }
  inline bool HasMIDI() const { return mMIDI.valid() && mMIDI->TryToCache(); }
  inline void ResetPosition();
  inline void WaitForResource(EPlayState before);
  inline uint GetPulsesPerRhythm(ESequenceRhythm rhythm) const;
  inline void NotifySystemEvent(ESequenceSystemEvent event, float time = 0.f) {
    NotifyEvent(CMIDIEvent::FromSystemEvent(mPulse, event, time, 0));
  }

  mutable rstl::optional_object< TCachedToken< CAudioMIDI > > mMIDI;
  uint mId;
  TimeSource mTimeSource;
  EPlayState mState;
  EPlayState mPreviousState;
  ESequenceRhythm mBeatResolution;
  int mSlavedId;
  float mTimeScale;
  float mTimeOffset;
  float mTime;
  int mPlayingVoiceId; // whose time it was last
  float mAccumulatedTime; // since the last pulse
  uint mPulse;
  float mPulseDuration;
  CAudioMIDI::CTimeSignature mTimeSignature;
  CAudioMIDI::CKeySignature mKeySignature;
  CMIDITrackInstance mTrack;
  bool mNotify;
  rstl::single_ptr< CMIDIAccumulation > mAccumulation;
  rstl::single_ptr< ISlot > mAccumulationSlot;
  TSignalR< void, const CMIDIEvent& > mEventSignal;
  TSignalR< void, const CMIDIEvent& > mAllEventsSignal; // even of what isn't to be heard
  TSignalR< void, const CAudioMIDI::CMetaMessage& > mMetaMessageSignal;
  uint mLastNotifiedPulse;
  rstl::array< rstl::vector< CMIDIEvent >, 8 > mLastEvents; // by their types, each for all channels
};
CHECK_SIZEOF(CAudioMIDIInstance, 0x180);

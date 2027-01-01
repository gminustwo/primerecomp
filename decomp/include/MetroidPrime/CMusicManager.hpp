#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "Kyoto/Audio/CRetronomeSignalData.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "MetroidPrime/CMIDISequenceListV2.hpp"
#include "MetroidPrime/CSampleBankHintManager.hpp"
#include "MetroidPrime/NMusicManager.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/array.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAudioSoundEffect;
class CMusicDataGOC;
class CObjectId;
class CStateManager;
struct SLdrMixStateData;
struct SLdrMixStateTransitionData;
struct SLdrMusicData;

// The music's tracks, its songs for those who play along, and the changes from one mix of it to the next.
class CMusicManager {
public:
  enum EStartPaused { kSP_No, kSP_Yes }; // the values' names are guesses
  // What becomes of the tracks that fade out. The names are guesses.
  enum ETransitionType { kTT_Switch, kTT_Pause, kTT_Stop };

  struct SMusicTrack {
    SMusicTrack(const CObjectId& sound, const CObjectId& area, float volume, float fade, uint startSample,
                NMusicManager::ERetronomeTrack track, bool leadsBeat);
    SMusicTrack(const SMusicTrack& other) = default; // never moved

    void Play();
    void Stop();
    void ForceStop();
    void Pause();
    void UnpauseOrStart();
    void SetVolumeFade(float fade);
    void SetTargetVolume(float volume); // from where it is now, with a new fade

    inline float GetVolume() const; // the name is a guess

    CAudioHandle mHandle;
    TLockedToken< CAudioSoundEffect > mSound;
    float mVolume;       // at the start of the fade
    float mVolumeChange; // at its end
    float mFade;         // how much of it is done
    uint mStartSample;
    NMusicManager::ERetronomeTrack mTrack;
    bool mLeadsBeat; // the music's beat is its own
  };

  struct SStateTransition {
    SStateTransition(NMusicManager::EMixState state, NMusicManager::ESynchronization synchronization, float delay,
                     NMusicManager::EMusicFadeTimeUnitType delayUnit, const CMayaSpline& fadeIn,
                     NMusicManager::EMusicFadeTimeUnitType fadeInUnit, const CMayaSpline& fadeOut,
                     NMusicManager::EMusicFadeTimeUnitType fadeOutUnit, TUniqueId requester, ETransitionType type,
                     uint startSample, EStartPaused startPaused);
    SStateTransition(const SStateTransition& other);
    SStateTransition& operator=(const SStateTransition& other) = default;

    NMusicManager::EMixState mState;
    NMusicManager::ESynchronization mSynchronization;
    float mDelay;
    NMusicManager::EMusicFadeTimeUnitType mDelayUnit;
    CMayaSpline mFadeIn;
    NMusicManager::EMusicFadeTimeUnitType mFadeInUnit;
    CMayaSpline mFadeOut;
    NMusicManager::EMusicFadeTimeUnitType mFadeOutUnit;
    TUniqueId mRequester;
    ETransitionType mType;
    uint mStartSample;
    EStartPaused mStartPaused;
  };

  // The song that goes with a mix, and whose beat it follows.
  struct CMIDIStateData {
    inline CMIDIStateData(const CObjectTag& song, NMusicManager::ERetronomeTrack track) : mSong(song), mTrack(track) {}

    CObjectTag mSong;
    NMusicManager::ERetronomeTrack mTrack;
  };

  CMusicManager();
  ~CMusicManager();

  void Initialize(CStateManager& mgr);
  void Update(CStateManager& mgr, float dt);
  void BeginShutdown(CStateManager& mgr);
  void ShutdownSystem(CStateManager& mgr);
  void ShutdownUpdate(CStateManager& mgr, float dt);

  void RegisterMusicData(CStateManager& mgr, TUniqueId id, const CObjectId& area, const SLdrMusicData& data);
  void UnregisterMusicData(CStateManager& mgr, TUniqueId id);
  void RequestTransition(CStateManager& mgr, TUniqueId requester, NMusicManager::EMixState state,
                         const rstl::vector< SLdrMixStateTransitionData, SScriptAllocator >& transitions,
                         NMusicManager::ESynchronization synchronization, uint startSample, EStartPaused startPaused);
  void PlayDefaultMusic(CStateManager& mgr);
  void DelayDefaultMusic();
  void AllowDefaultMusic(CStateManager& mgr);
  void StartMusic(CStateManager& mgr, TUniqueId requester, const CMayaSpline* fade);
  void ResetAndStartMusic(CStateManager& mgr, TUniqueId requester, const CMayaSpline* fade);
  void StopCurrentMusic();
  void ForceStopCurrentMusic();
  void FadeOutAndPauseMusic(CStateManager& mgr, TUniqueId requester, const CMayaSpline* fade);
  void FadeOutAndResetMusic(CStateManager& mgr, TUniqueId requester, const CMayaSpline* fade);

  void CullMIDISequences();
  rstl::single_ptr< ISlot > RegisterMIDIChannelCallback(CStateManager& mgr, float offset, uint channel,
                                                        TFunctorR< void, CStateManager&, const CMIDIEvent& > callback);
  rstl::single_ptr< ISlot > RegisterMIDISystemCallback(CStateManager& mgr, float offset, ESequenceRhythm rhythm,
                                                       TFunctorR< void, CStateManager&, const CMIDIEvent& > callback);
  bool IsPlayingMIDIData() const;
  float GetTempoFromMIDI(float offset) const;
  float GetTempoBPMFromMIDI(float offset) const;
  CAudioMIDI::CKeySignature GetKeySignature(float offset) const;
  CAudioMIDI::CTimeSignature GetTimeSignature(float offset) const;
  float TimeUntilNextBeat(float offset, ESequenceRhythm rhythm);
  float TimeSinceLastBeat(float offset, ESequenceRhythm rhythm);
  CMIDIEvent GetLastMIDIEvent(float offset, uint channel, CMIDIEvent::EType type) const;
  CSampleBankHintManager& SampleBankHintManager(uint channel);
  const CSampleBankHintManager& GetSampleBankHintManager(uint channel) const;

private:
  typedef rstl::vector< SMusicTrack > TTracks;

  // How far the current transition is. The name is a guess, as are its members'.
  struct SProgress {
    inline SProgress(bool waiting, bool playAfterWait, bool fadingIn, bool fadingOut)
    : mWaitTime(0.f)
    , mFadeInTime(0.f)
    , mFadeOutTime(0.f)
    , mWaiting(waiting)
    , mPlayAfterWait(playAfterWait)
    , mFadingIn(fadingIn)
    , mFadingOut(fadingOut) {}

    float mWaitTime;
    float mFadeInTime;
    float mFadeOutTime;
    bool mWaiting;
    bool mPlayAfterWait;
    bool mFadingIn;
    bool mFadingOut;
  };

  static void StopTracks(TTracks& tracks);
  static void ForceStopTracks(TTracks& tracks);
  static void SetTargetVolume(TTracks& tracks, float volume);
  static const SLdrMixStateTransitionData*
  FindBestTransitionData(NMusicManager::EMixState from,
                         const rstl::vector< SLdrMixStateTransitionData, SScriptAllocator >& transitions);
  static const CMusicDataGOC* GetMusicDataComponentById(const CStateManager& mgr, TUniqueId id);

  void RetronomeEventCallback(NAxal::EEventType type, uint number, const NAxal::SRetronomeBeatSettings& settings);
  void RequestTransitionInternal(CStateManager& mgr, TUniqueId requester, NMusicManager::EMixState state,
                                 const SLdrMixStateTransitionData* transition,
                                 NMusicManager::ESynchronization synchronization, uint startSample,
                                 EStartPaused startPaused);
  bool GetMixStateDataById(const CStateManager& mgr, NMusicManager::EMixState state,
                           const SLdrMixStateData*& data) const;
  void CheckQueuedTransition(CStateManager& mgr);
  void StartQueuedTransition(CStateManager& mgr);
  void UpdateCurrentTransition(CStateManager& mgr, float dt);
  // Nothing while the music has no beat.
  rstl::optional_object< float > SecondsToTimeUnits(NMusicManager::EMusicFadeTimeUnitType unit, float time) const;
  rstl::optional_object< float > TimeUnitsToSeconds(NMusicManager::EMusicFadeTimeUnitType unit, float time) const;
  void ActivateMixStateMIDI(CStateManager& mgr, NMusicManager::EMixState state);
  void UpdateHints(CStateManager& mgr, float dt);
  void FadeOutCurrentMusicAndStopOrPause(CStateManager& mgr, TUniqueId requester, const CMayaSpline* fade,
                                         ETransitionType type);

  rstl::vector< TUniqueId > mMixStateOwners; // the component each mix's data comes from
  rstl::vector< CMIDIStateData > mMIDIStates;
  TTracks mTracksA;
  TTracks mTracksB;
  CMIDISequenceListV2 mSequences;
  rstl::array< CSampleBankHintManager, 17 > mHintManagers; // for each channel
  rstl::optional_object< SStateTransition > mCurrent;
  rstl::optional_object< SStateTransition > mQueued;
  rstl::optional_object< SProgress > mProgress; // while there is something to do
  rstl::single_ptr< ISlot > mRetronomeConnection;
  TTracks* mOldTracks; // these two change places
  TTracks* mCurrentTracks;
  float mBeatsPerSecond; // these four are 0 while there is no beat
  float mMeasuresPerSecond;
  float mBeatDuration;
  float mMeasureDuration;
  float mStartDelay; // until then music only starts paused
  bool mDefaultMusicDelayed;
  bool mDefaultMusicPending;
};
CHECK_SIZEOF(CMusicManager, 0x778);
CHECK_SIZEOF(CMusicManager::SMusicTrack, 0x38);
CHECK_SIZEOF(CMusicManager::SStateTransition, 0xa0);
CHECK_SIZEOF(CMusicManager::CMIDIStateData, 0x38);

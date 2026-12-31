#include "MetroidPrime/CMusicManager.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CMusicDataGOC.hpp"
#include "MetroidPrime/Components/CMusicStateControllerGOC.hpp"
#include "MetroidPrime/Components/CMusicSystemTransportGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMixStateData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMixStateTransitionData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMusicData.hpp"

using namespace NMusicManager;

static const float skMinRate = 1.1920929e-07f; // anything slower is no beat at all

// Some of the loaded numbers are really floats.
static inline float AsFloat(const uint& bits) { return *reinterpret_cast< const float* >(&bits); }

CMusicManager::SMusicTrack::SMusicTrack(const CObjectId& sound, const CObjectId& area, float volume, float fade,
                                        uint startSample, ERetronomeTrack track, bool leadsBeat)
: mSound(gpResourceStore->GetObj(CObjectTag(CAudioSoundEffect::ResType(), sound, area, nullptr)))
, mVolume(0.f)
, mVolumeChange(volume)
, mFade(fade)
, mStartSample(startSample)
, mTrack(track)
, mLeadsBeat(leadsBeat) {}

inline float CMusicManager::SMusicTrack::GetVolume() const {
  return CMath::Clamp(0.f, mVolume + mVolumeChange * mFade, 1.f);
}

void CMusicManager::SMusicTrack::Play() {
  NAudioManager::SSoundParameters parms;
  parms.mStartSampleIndex = mStartSample;
  mHandle = mSound->Play(parms);
  mHandle.MakeRetronomeMusicForChannel(mTrack);
  if (mLeadsBeat && mTrack != kRT_Music) {
    mHandle.MakeRetronomeMusicForChannel(kRT_Music);
  }
  mHandle.SetVolume(GetVolume());
  mHandle.MarkAsMusic();
}

void CMusicManager::SMusicTrack::Stop() { mHandle.Stop(); }

void CMusicManager::SMusicTrack::ForceStop() { mHandle.ForceStop(); }

void CMusicManager::SMusicTrack::Pause() { mHandle.SetPaused(true); }

void CMusicManager::SMusicTrack::UnpauseOrStart() {
  if (mHandle.IsPlaying()) {
    mHandle.SetPaused(false);
  } else {
    Play();
  }
}

void CMusicManager::SMusicTrack::SetVolumeFade(float fade) {
  mFade = fade;
  mHandle.SetVolume(GetVolume());
}

void CMusicManager::SMusicTrack::SetTargetVolume(float volume) {
  mVolume = GetVolume();
  mVolumeChange = volume - mVolume;
  mFade = 0.f;
}

CMusicManager::SStateTransition::SStateTransition(EMixState state, ESynchronization synchronization, float delay,
                                                  EMusicFadeTimeUnitType delayUnit, const CMayaSpline& fadeIn,
                                                  EMusicFadeTimeUnitType fadeInUnit, const CMayaSpline& fadeOut,
                                                  EMusicFadeTimeUnitType fadeOutUnit, TUniqueId requester,
                                                  ETransitionType type, uint startSample, EStartPaused startPaused)
: mState(state)
, mSynchronization(synchronization)
, mDelay(delay)
, mDelayUnit(delayUnit)
, mFadeIn(fadeIn)
, mFadeInUnit(fadeInUnit)
, mFadeOut(fadeOut)
, mFadeOutUnit(fadeOutUnit)
, mRequester(requester)
, mType(type)
, mStartSample(startSample)
, mStartPaused(startPaused) {}

CMusicManager::SStateTransition::SStateTransition(const SStateTransition& other) = default;

CMusicManager::CMusicManager()
: mSequences(8)
, mHintManagers()
, mOldTracks(&mTracksA)
, mCurrentTracks(&mTracksB)
, mBeatsPerSecond(0.f)
, mMeasuresPerSecond(0.f)
, mBeatDuration(0.f)
, mMeasureDuration(0.f)
, mStartDelay(0.5f)
, mDefaultMusicDelayed(false)
, mDefaultMusicPending(false) {
  mMixStateOwners.reserve(kMS_Count);
  mMixStateOwners.assign(kMS_Count, kInvalidUniqueId);
  mMIDIStates.reserve(kMS_Count);
  mMIDIStates.assign(kMS_Count, CMIDIStateData(CObjectTag::Invalid(), kRT_Music));
  for (uint i = 0; i < 17; ++i) {
    mHintManagers[i] = CSampleBankHintManager(i);
  }
}

CMusicManager::~CMusicManager() { ForceStopCurrentMusic(); }

void CMusicManager::ForceStopCurrentMusic() {
  ForceStopTracks(*mOldTracks);
  ForceStopTracks(*mCurrentTracks);
}

void CMusicManager::Initialize(CStateManager& mgr) {
  mSequences.InitTimeZeroSequence();
  mSequences.Start(mgr, kSR_None);
  const float step = CGameArchitectureSupport::GetSimulationTimeStep();
  mRetronomeConnection = mgr.GameData()->ConnectToMusicChannelRetronomeSignal(
      FRetronomeCallback(this, &CMusicManager::RetronomeEventCallback), kRT_Music, step + step, 1 << NAxal::kET_Beat);
}

void CMusicManager::RetronomeEventCallback(NAxal::EEventType type, uint, const NAxal::SRetronomeBeatSettings& settings) {
  switch (type) {
  case NAxal::kET_Beat:
    if (mQueued.valid() && mQueued->mSynchronization == kS_Beat) {
      mQueued->mSynchronization = kS_None;
    }
    break;
  case NAxal::kET_Measure:
    if (mQueued.valid() && mQueued->mSynchronization == kS_Measure) {
      mQueued->mSynchronization = kS_None;
    }
    break;
  case NAxal::kET_TempoEnd:
  case NAxal::kET_MeasureEnd:
  case NAxal::kET_TempoStart:
  case NAxal::kET_MeasureStart:
  case NAxal::kET_TempoChange:
  case NAxal::kET_MeasureChange:
  case NAxal::kET_Synchronize:
    if (settings.mTempo > skMinRate) {
      mBeatsPerSecond = settings.mTempo / 60.f;
      mBeatDuration = FastReciprocalF(mBeatsPerSecond);
      if (settings.mBeatsPerMeasure != 0) {
        mMeasuresPerSecond = mBeatsPerSecond / float(settings.mBeatsPerMeasure);
        mMeasureDuration = mBeatDuration * float(settings.mBeatsPerMeasure);
      } else {
        mMeasuresPerSecond = 0.f;
        mMeasureDuration = 0.f;
      }
    } else {
      mBeatDuration = 0.f;
      mMeasureDuration = 0.f;
      mBeatsPerSecond = 0.f;
      mMeasuresPerSecond = 0.f;
    }
    break;
  default:
    break;
  }
}

void CMusicManager::RegisterMusicData(CStateManager&, TUniqueId id, const CObjectId& area, const SLdrMusicData& data) {
  for (const SLdrMixStateData& mix : data.x150_) {
    const EMixState state = EMixState(mix.mMixStateType);
    if (state == kMS_Current) {
      return;
    }
    if (mMixStateOwners[state] == id || mMixStateOwners[state] == kInvalidUniqueId) {
      mMixStateOwners[state] = id;
      if (data.x178_ == CObjectId::Invalid()) {
        mMIDIStates[state] = CMIDIStateData(CObjectTag::Invalid(), kRT_Music);
      } else {
        mMIDIStates[state] = CMIDIStateData(CObjectTag(CAudioMIDI::ResType(), data.x178_, area, nullptr),
                                            ERetronomeTrack(data.mMusicDataTracks.mMusicDataRetronomeTrack));
      }
    }
  }
}

void CMusicManager::UnregisterMusicData(CStateManager& mgr, TUniqueId id) {
  if (mQueued.valid() && mMixStateOwners[mQueued->mState] == id) {
    mQueued.clear();
  }
  if (mCurrent.valid() && mMixStateOwners[mCurrent->mState] == id) {
    mSequences.ReleaseResource(mgr);
    ForceStopCurrentMusic();
    mCurrent.clear();
    mProgress.clear();
  }
  for (int i = 0; i < mMixStateOwners.size(); ++i) {
    if (mMixStateOwners[i] == id) {
      mMixStateOwners[i] = kInvalidUniqueId;
      mMIDIStates[i] = CMIDIStateData(CObjectTag::Invalid(), kRT_Music);
    }
  }
}

void CMusicManager::RequestTransition(CStateManager& mgr, TUniqueId requester, EMixState state,
                                      const rstl::vector< SLdrMixStateTransitionData, SScriptAllocator >& transitions,
                                      ESynchronization synchronization, uint startSample, EStartPaused startPaused) {
  const EMixState current = mCurrent.valid() ? mCurrent->mState : kMS_Invalid;
  if (state == current) {
    mQueued.clear();
    return;
  }
  RequestTransitionInternal(mgr, requester, state, FindBestTransitionData(current, transitions), synchronization,
                            startSample, startPaused);
}

// The first one from that mix, else the last one from any.
const SLdrMixStateTransitionData* CMusicManager::FindBestTransitionData(
    EMixState from, const rstl::vector< SLdrMixStateTransitionData, SScriptAllocator >& transitions) {
  const SLdrMixStateTransitionData* best = nullptr;
  for (const SLdrMixStateTransitionData& transition : transitions) {
    const EMixState state = EMixState(transition.mMixStateType);
    if (state == from) {
      return &transition;
    }
    if (state == kMS_Any) {
      best = &transition;
    }
  }
  return best;
}

void CMusicManager::RequestTransitionInternal(CStateManager& mgr, TUniqueId requester, EMixState state,
                                              const SLdrMixStateTransitionData* transition,
                                              ESynchronization synchronization, uint startSample,
                                              EStartPaused startPaused) {
  mQueued.clear();
  const CMayaSpline* fadeOut = nullptr;
  EMusicFadeTimeUnitType fadeOutUnit = kFTU_Seconds;
  if (mCurrent.valid() && mCurrent->mState != kMS_Invalid) {
    const SLdrMixStateData* current;
    if (!GetMixStateDataById(mgr, mCurrent->mState, current)) {
      return;
    }
    fadeOut = &current->x88_;
    fadeOutUnit = EMusicFadeTimeUnitType(current->mMusicFadeTimeUnitType);
  }
  const SLdrMixStateData* data;
  if (!GetMixStateDataById(mgr, state, data)) {
    return;
  }
  float delay = AsFloat(data->xc8_);
  const CMayaSpline* fadeIn = &data->x50_;
  EMusicFadeTimeUnitType fadeInUnit = EMusicFadeTimeUnitType(data->mMusicFadeTimeUnitType);
  EMusicFadeTimeUnitType delayUnit = fadeInUnit;
  if (transition != nullptr) {
    if (transition->x84_) {
      delay = AsFloat(transition->x78_);
      delayUnit = EMusicFadeTimeUnitType(transition->x74_);
    }
    if (transition->x85_) {
      fadeInUnit = EMusicFadeTimeUnitType(transition->x7c_);
      fadeIn = &transition->x0_;
    }
    if (transition->x86_) {
      fadeOutUnit = EMusicFadeTimeUnitType(transition->x80_);
      fadeOut = &transition->x38_;
    }
  }
  if (fadeOut == nullptr) {
    fadeOut = fadeIn;
  }
  if (mStartDelay > 0.f) {
    startPaused = kSP_Yes;
  }
  mQueued.assign(SStateTransition(state, synchronization, delay, delayUnit, *fadeIn, fadeInUnit, *fadeOut, fadeOutUnit,
                                  requester, kTT_Switch, startSample, startPaused));
  CheckQueuedTransition(mgr);
}

const CMusicDataGOC* CMusicManager::GetMusicDataComponentById(const CStateManager& mgr, TUniqueId id) {
  return CMusicDataGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id));
}

bool CMusicManager::GetMixStateDataById(const CStateManager& mgr, EMixState state, const SLdrMixStateData*& data) const {
  const TUniqueId id = mMixStateOwners[state];
  if (id != kInvalidUniqueId) {
    if (const CMusicDataGOC* const music = GetMusicDataComponentById(mgr, id)) {
      data = music->GetMixStateData(state);
      return data != nullptr;
    }
  }
  return false;
}

void CMusicManager::CheckQueuedTransition(CStateManager& mgr) {
  if (!mQueued.valid() || mQueued->mSynchronization != kS_None) {
    return;
  }
  if (mQueued->mDelayUnit != kFTU_Seconds) {
    const rstl::optional_object< float > delay = TimeUnitsToSeconds(mQueued->mDelayUnit, mQueued->mDelay);
    mQueued->mDelay = delay.valid() ? *delay : 0.f;
    mQueued->mDelayUnit = kFTU_Seconds;
  }
  StartQueuedTransition(mgr);
}

void CMusicManager::UpdateCurrentTransition(CStateManager& mgr, float dt) {
  if (!mCurrent.valid() || !mProgress.valid()) {
    return;
  }
  if (mProgress->mWaiting) {
    mProgress->mWaitTime += dt;
    if (mProgress->mWaitTime >= mCurrent->mDelay) {
      const bool plays = mCurrent->mStartPaused == kSP_No;
      if (mProgress->mPlayAfterWait && plays) {
        for (SMusicTrack& track : *mCurrentTracks) {
          track.Play();
        }
      }
      mProgress->mFadingIn = plays;
      mProgress->mWaiting = false;
    }
  }
  if (mProgress->mFadingIn) {
    mProgress->mFadeInTime += dt;
    float fade = 1.f;
    bool ends = true;
    if (mCurrent->mFadeIn.GetKnotCount() != 0) {
      const rstl::optional_object< float > time = SecondsToTimeUnits(mCurrent->mFadeInUnit, mProgress->mFadeInTime);
      if (time.valid()) {
        fade = CMath::Clamp(0.f, mCurrent->mFadeIn.EvaluateAt(*time, nullptr), 1.f);
        ends = mCurrent->mFadeIn.GetMaxTime() <= *time;
      }
    }
    if (ends) {
      mProgress->mFadingIn = false;
    }
    for (SMusicTrack& track : *mCurrentTracks) {
      if (track.mVolumeChange > 0.f) {
        track.SetVolumeFade(fade);
      }
    }
  }
  if (mProgress->mFadingOut) {
    mProgress->mFadeOutTime += dt;
    float fade = 1.f;
    bool ends = true;
    if (mCurrent->mFadeOut.GetKnotCount() != 0) {
      const rstl::optional_object< float > time = SecondsToTimeUnits(mCurrent->mFadeOutUnit, mProgress->mFadeOutTime);
      if (time.valid()) {
        fade = CMath::Clamp(0.f, 1.f - mCurrent->mFadeOut.EvaluateAt(*time, nullptr), 1.f);
        ends = mCurrent->mFadeOut.GetMaxTime() <= *time;
      }
    }
    if (ends) {
      mProgress->mFadingOut = false;
    }
    for (SMusicTrack& track : *mCurrentTracks) {
      if (track.mVolumeChange < 0.f) {
        track.SetVolumeFade(fade);
      }
      if (!mProgress->mFadingOut) {
        if (mCurrent->mType == kTT_Pause) {
          track.Pause();
        } else if (mCurrent->mType == kTT_Stop) {
          track.Stop();
        }
      }
    }
    for (SMusicTrack& track : *mOldTracks) {
      track.SetVolumeFade(fade);
    }
    if (!mProgress->mFadingOut) {
      StopTracks(*mOldTracks);
      mOldTracks->clear();
    }
  }
  if (!mProgress->mWaiting && !mProgress->mFadingIn && !mProgress->mFadingOut) {
    ActivateMixStateMIDI(mgr, mCurrent->mState);
    if (mCurrent->mRequester != kInvalidUniqueId) {
      if (CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(mCurrent->mRequester)) {
        if (CMusicStateControllerGOC* const controller = CMusicStateControllerGOC::CastToPtr(component)) {
          controller->NotifyTransitionFinished(mgr);
        }
        if (CMusicSystemTransportGOC* const transport = CMusicSystemTransportGOC::CastToPtr(component)) {
          transport->NotifyActionCompleted(mgr);
        }
      }
    }
    mSequences.SendEventWithLastPulse(mgr, CMIDIEvent::FromSystemEvent(0, kSSE_TransitionFinished, 0.f, 0));
    mProgress.clear();
  }
}

rstl::optional_object< float > CMusicManager::SecondsToTimeUnits(EMusicFadeTimeUnitType unit, float time) const {
  switch (unit) {
  case kFTU_Seconds:
    return time;
  case kFTU_Beats:
    if (mBeatsPerSecond > skMinRate) {
      return mBeatsPerSecond * time;
    }
    break;
  case kFTU_Measures:
    if (mMeasuresPerSecond > skMinRate) {
      return mMeasuresPerSecond * time;
    }
    break;
  }
  return rstl::optional_object< float >();
}

void CMusicManager::StopTracks(TTracks& tracks) {
  for (SMusicTrack& track : tracks) {
    if (track.mHandle.IsPaused()) {
      track.ForceStop();
    } else {
      track.Stop();
    }
  }
}

void CMusicManager::ActivateMixStateMIDI(CStateManager& mgr, EMixState state) {
  mSequences.CullMIDISequences();
  const CMIDIStateData& data = mMIDIStates[state];
  if (!(mSequences.GetTag() == data.mSong)) {
    mSequences.SetResource(mgr, gpResourceStore, data.mSong);
  }
  mSequences.SetLoopMode(data.mTrack > kRT_Music ? CAudioMIDITimelineSequencer::kLM_Restart
                                                 : CAudioMIDITimelineSequencer::kLM_None);
}

rstl::optional_object< float > CMusicManager::TimeUnitsToSeconds(EMusicFadeTimeUnitType unit, float time) const {
  if (__builtin_fabsf(time) < 1e-5f) {
    return 0.f;
  }
  switch (unit) {
  case kFTU_Seconds:
    return time;
  case kFTU_Beats:
    if (mBeatDuration > skMinRate) {
      return mBeatDuration * time;
    }
    break;
  case kFTU_Measures:
    if (mMeasureDuration > skMinRate) {
      return mMeasureDuration * time;
    }
    break;
  }
  return rstl::optional_object< float >();
}

void CMusicManager::StartQueuedTransition(CStateManager& mgr) {
  const TUniqueId currentOwner = mCurrent.valid() ? mMixStateOwners[mCurrent->mState] : kInvalidUniqueId;
  const TUniqueId owner = mMixStateOwners[mQueued->mState];
  const ETransitionType type = mQueued->mType;
  const EStartPaused startPaused = mQueued->mStartPaused;
  const bool sameMusic = currentOwner == owner;
  const bool startsAgain =
      sameMusic && (mCurrent->mStartSample != mQueued->mStartSample || startPaused == kSP_Yes);
  if ((mCurrent.valid() && !sameMusic) || startsAgain) {
    StopTracks(*mOldTracks);
    mOldTracks->clear();
    TTracks* const tracks = mCurrentTracks;
    mCurrentTracks = mOldTracks;
    mOldTracks = tracks;
    SetTargetVolume(*mOldTracks, 0.f);
  }
  const bool waits = mQueued->mDelay > 0.f;
  bool playAfterWait = false;
  if (!sameMusic || !mCurrent.valid() || startsAgain) {
    const CMusicDataGOC* const music = GetMusicDataComponentById(mgr, owner);
    const SLdrMusicDataTracks& tracks = music->GetTrackList();
    const int count = music->GetNumTracks();
    mCurrentTracks->clear();
    mCurrentTracks->reserve(count);
    const int leader = tracks.mMusicDataRetronomeTrack;
    const SLdrMixStateData* const data = music->GetMixStateDataRequired(mQueued->mState);
    const float fade = mQueued->mFadeIn.GetKnotCount() != 0 ? mQueued->mFadeIn.EvaluateAt(0.f, nullptr) : 1.f;
    const CObjectId& area = music->EntityGOC()->GetAreaAssetId();
    const CObjectId* const sounds = &tracks.x0_;
    const uint* const volumes = &data->mMusicTrackDataList.x0_;
    for (int i = 0; i < count; ++i) {
      const ERetronomeTrack track = ERetronomeTrack(i + 1);
      const float volume = NAxal::ConvertDbToSaturatedScale(AsFloat(volumes[i]));
      const bool leads = track == leader;
      mCurrentTracks->emplace_back(sounds[i], area, volume, fade, mQueued->mStartSample, track, leads);
      if (startPaused != kSP_Yes && !waits) {
        mCurrentTracks->back().Play();
      }
    }
    playAfterWait = waits;
  }
  if (sameMusic && !startsAgain) {
    const SLdrMixStateData* const data =
        GetMusicDataComponentById(mgr, currentOwner)->GetMixStateDataRequired(mQueued->mState);
    const uint* volume = &data->mMusicTrackDataList.x0_;
    for (SMusicTrack& track : *mCurrentTracks) {
      const bool goesSilent = type == kTT_Pause || type == kTT_Stop;
      track.SetTargetVolume(goesSilent ? 0.f : NAxal::ConvertDbToSaturatedScale(AsFloat(*volume)));
      track.UnpauseOrStart();
      ++volume;
    }
  }
  bool fadesOut = false;
  for (const SMusicTrack& track : *mOldTracks) {
    fadesOut |= track.mVolumeChange < 0.f;
  }
  bool fadesIn = false;
  for (const SMusicTrack& track : *mCurrentTracks) {
    fadesIn |= track.mVolumeChange > 0.f;
    fadesOut |= track.mVolumeChange < 0.f;
  }
  mProgress = SProgress(waits, playAfterWait, fadesIn && startPaused != kSP_Yes && !(mQueued->mDelay > 0.f), fadesOut);
  if (mQueued->mRequester != kInvalidUniqueId) {
    if (CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(mQueued->mRequester)) {
      if (CMusicStateControllerGOC* const controller = CMusicStateControllerGOC::CastToPtr(component)) {
        controller->NotifyTransitionStarted(mgr);
      }
    }
  }
  ActivateMixStateMIDI(mgr, mQueued->mState);
  mSequences.SendEventWithLastPulse(mgr, CMIDIEvent::FromSystemEvent(0, kSSE_TransitionStarted, 0.f, 0));
  mCurrent.assign(*mQueued);
  mQueued.clear();
}

void CMusicManager::UpdateHints(CStateManager& mgr, float dt) {
  for (CSampleBankHintManager& manager : mHintManagers) {
    manager.UpdateHints(dt, mgr);
  }
}

void CMusicManager::Update(CStateManager& mgr, float dt) {
  if (mStartDelay > 0.f) {
    mStartDelay -= dt;
    if (mStartDelay <= 0.f && mCurrent.valid()) {
      RequestTransitionInternal(mgr, kInvalidUniqueId, mCurrent->mState, nullptr, kS_None, mCurrent->mStartSample,
                                kSP_No);
    }
  }
  UpdateCurrentTransition(mgr, dt);
  CheckQueuedTransition(mgr);
  UpdateHints(mgr, dt);
  if (mCurrent.valid()) {
    const ERetronomeTrack track = mMIDIStates[mCurrent->mState].mTrack;
    if (track != kRT_Music) {
      mSequences.Timeline().SetTimeFromMusicChannel(track);
    } else {
      mSequences.Timeline().AdvanceTime(dt);
    }
  }
  mSequences.Advance(mgr);
}

void CMusicManager::BeginShutdown(CStateManager& mgr) {
  ForceStopCurrentMusic();
  mTracksA.clear();
  mTracksB.clear();
  mSequences.Stop(mgr, kSR_None);
  mSequences.Clear();
  mSequences.ReleaseResource(mgr);
}

void CMusicManager::ShutdownSystem(CStateManager&) {}

void CMusicManager::ShutdownUpdate(CStateManager& mgr, float dt) { UpdateHints(mgr, dt); }

void CMusicManager::PlayDefaultMusic(CStateManager& mgr) {
  if (mDefaultMusicDelayed) {
    mDefaultMusicPending = true;
    return;
  }
  SLdrMixStateTransitionData transition;
  transition.x84_ = true; // at once
  transition.x78_ = 0;
  RequestTransitionInternal(mgr, kInvalidUniqueId, kMS_Default, &transition, kS_None, 0, kSP_No);
}

void CMusicManager::DelayDefaultMusic() { mDefaultMusicDelayed = true; }

void CMusicManager::AllowDefaultMusic(CStateManager& mgr) {
  if (!mDefaultMusicDelayed) {
    return;
  }
  mDefaultMusicDelayed = false;
  if (mDefaultMusicPending) {
    mDefaultMusicPending = false;
    PlayDefaultMusic(mgr);
  }
}

void CMusicManager::StartMusic(CStateManager& mgr, TUniqueId requester, const CMayaSpline* fade) {
  SLdrMixStateTransitionData transition;
  if (fade != nullptr) {
    transition.x85_ = true;
    transition.x0_ = *fade;
    transition.x7c_ = ELdrMusicFadeTimeUnitType(kFTU_Seconds);
  }
  if (mCurrent.valid() && mCurrent->mState != kMS_Invalid) {
    RequestTransitionInternal(mgr, requester, mCurrent->mState, &transition, kS_None, mCurrent->mStartSample, kSP_No);
  }
}

void CMusicManager::ResetAndStartMusic(CStateManager& mgr, TUniqueId requester, const CMayaSpline* fade) {
  StopCurrentMusic();
  StartMusic(mgr, requester, fade);
}

void CMusicManager::StopCurrentMusic() {
  StopTracks(*mCurrentTracks);
  StopTracks(*mOldTracks);
}

void CMusicManager::FadeOutAndPauseMusic(CStateManager& mgr, TUniqueId requester, const CMayaSpline* fade) {
  FadeOutCurrentMusicAndStopOrPause(mgr, requester, fade, kTT_Pause);
}

void CMusicManager::FadeOutCurrentMusicAndStopOrPause(CStateManager& mgr, TUniqueId requester, const CMayaSpline* fade,
                                                      ETransitionType type) {
  if (!mCurrent.valid()) {
    return;
  }
  mQueued.assign(SStateTransition(mCurrent->mState, kS_None, 0.f, kFTU_Seconds, mCurrent->mFadeIn,
                                  mCurrent->mFadeInUnit, fade != nullptr ? *fade : mCurrent->mFadeOut,
                                  fade != nullptr ? kFTU_Seconds : mCurrent->mFadeOutUnit, requester, type,
                                  mCurrent->mStartSample, kSP_No));
  CheckQueuedTransition(mgr);
}

void CMusicManager::FadeOutAndResetMusic(CStateManager& mgr, TUniqueId requester, const CMayaSpline* fade) {
  FadeOutCurrentMusicAndStopOrPause(mgr, requester, fade, kTT_Stop);
}

void CMusicManager::SetTargetVolume(TTracks& tracks, float volume) {
  for (SMusicTrack& track : tracks) {
    track.SetTargetVolume(volume);
  }
}

void CMusicManager::ForceStopTracks(TTracks& tracks) {
  for (SMusicTrack& track : tracks) {
    track.ForceStop();
  }
  tracks.clear();
}

void CMusicManager::CullMIDISequences() { mSequences.CullMIDISequences(); }

rstl::single_ptr< ISlot >
CMusicManager::RegisterMIDIChannelCallback(CStateManager& mgr, float offset, uint channel,
                                           TFunctorR< void, CStateManager&, const CMIDIEvent& > callback) {
  return mSequences.RegisterMIDIChannelCallback(mgr, offset, channel, callback);
}

rstl::single_ptr< ISlot >
CMusicManager::RegisterMIDISystemCallback(CStateManager& mgr, float offset, ESequenceRhythm rhythm,
                                          TFunctorR< void, CStateManager&, const CMIDIEvent& > callback) {
  return mSequences.RegisterMIDISystemCallback(mgr, offset, rhythm, callback);
}

bool CMusicManager::IsPlayingMIDIData() const { return mSequences.PlayingMIDIDData(); }

float CMusicManager::GetTempoFromMIDI(float offset) const { return mSequences.GetTempoFromMIDI(offset); }

float CMusicManager::GetTempoBPMFromMIDI(float offset) const { return 60.f / mSequences.GetTempoFromMIDI(offset); }

CAudioMIDI::CKeySignature CMusicManager::GetKeySignature(float offset) const {
  return mSequences.GetKeySignature(offset);
}

CAudioMIDI::CTimeSignature CMusicManager::GetTimeSignature(float offset) const {
  return mSequences.GetTimeSignature(offset);
}

float CMusicManager::TimeUntilNextBeat(float offset, ESequenceRhythm rhythm) {
  return mSequences.TimeUntilNextBeat(offset, rhythm);
}

float CMusicManager::TimeSinceLastBeat(float offset, ESequenceRhythm rhythm) {
  return mSequences.TimeSinceLastBeat(offset, rhythm);
}

CMIDIEvent CMusicManager::GetLastMIDIEvent(float offset, uint channel, CMIDIEvent::EType type) const {
  return mSequences.GetLastEvent(offset, channel, type);
}

CSampleBankHintManager& CMusicManager::SampleBankHintManager(uint channel) { return mHintManagers[channel]; }

const CSampleBankHintManager& CMusicManager::GetSampleBankHintManager(uint channel) const {
  return mHintManagers[channel];
}

template class rstl::optional_object< CMusicManager::SStateTransition >;

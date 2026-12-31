#include "MetroidPrime/ScriptObjects/CScriptStreamedMusicMP1.hpp"

#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/TCastTo.hpp"

using NMP1AudioUtils::CStreamAudioManager;

static inline CStreamAudioManager::ESoftwareChannel ChannelFor(bool loop) {
  return loop ? CStreamAudioManager::kSC_Looped : CStreamAudioManager::kSC_OneShot;
}

static inline bool IsZero(float time) { return __builtin_fabsf(time) < 0.00001f; }

static inline rstl::optional_object< TToken< CAudioSoundEffect > > GetSound(const CObjectId& id, CObjectId area) {
  IObjectStore* const store = gpResourceStore;
  if (id == gkInvalidAssetId) {
    return rstl::optional_object< TToken< CAudioSoundEffect > >();
  }
  return TToken< CAudioSoundEffect >(store->GetObj(CObjectTag(CAudioSoundEffect::ResType(), id, area, nullptr)));
}

void* CScriptStreamedMusicMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptStreamedMusicMP1) {
    return const_cast< CScriptStreamedMusicMP1* >(this);
  }
  return CEntityMP1::TypesMatch(type);
}

CScriptStreamedMusicMP1::CScriptStreamedMusicMP1(const CEntityInfoMP1& info, const rstl::string& fileName,
                                                 bool noStopOnDeactivate, float fadeIn, float fadeOut, int volume,
                                                 bool loop, bool music, bool preload)
: CEntityMP1(info)
, mFileName(fileName)
, mNoStopOnDeactivate(noStopOnDeactivate)
, mLoop(loop)
, mMusic(music)
, mFadeIn(fadeIn)
, mFadeOut(fadeOut)
, mVolume(volume)
, mTimeToStart(0.f)
, mTimeToStop(0.f)
, mAutoPlay(false)
, mRunsInCinematics(false) {
  if (!IsAudioTrackNameSoftware(mFileName)) {
    mLoop = true;
  }
  if (preload) {
    mSound = GetSound(CStreamAudioManager::GetResourceForFile(mFileName), CStreamAudioManager::GetAreaAssetId());
    if (mSound.valid()) {
      mSound->Lock();
    }
  }
}

CScriptStreamedMusicMP1::~CScriptStreamedMusicMP1() {}

[[gnu::noinline]] bool CScriptStreamedMusicMP1::IsAudioTrackNameSoftware(const rstl::string& fileName) {
  return CStringExtras::CompareCaseInsensitive(fileName, rstl::string_l("sw")) == 0 ||
         CStringExtras::FindCaseInsensitive(fileName, rstl::string_l(".dsp")) != rstl::string::npos;
}

void CScriptStreamedMusicMP1::SetAutoPlayTimings(float start, float stop,
                                                 CStateManagerGameLogicMP1::ECinematicTimerUpdate update) {
  mTimeToStart = start;
  mTimeToStop = stop;
  mAutoPlay = true;
  mRunsInCinematics = update == CStateManagerGameLogicMP1::kCTU_Always;
}

void CScriptStreamedMusicMP1::Think(float dt, CStateManager& mgr) {
  CEntityMP1::Think(dt, mgr);
  if (!GetActive()) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mAutoPlay) {
    if (mRunsInCinematics || !logic.GetCameraManager()->IsInCinematicCamera()) {
      mTimeToStart = __builtin_fmaxf(mTimeToStart - dt, 0.f);
    }
    if (IsZero(mTimeToStart)) {
      Play(mgr);
      mAutoPlay = false;
    }
  } else if (mTimeToStop > 0.f) {
    mTimeToStop = __builtin_fmaxf(mTimeToStop - dt, 0.f);
    if (IsZero(mTimeToStop)) {
      Stop(mgr);
      logic.DeleteObjectRequest(GetUniqueId());
    }
  }
}

void CScriptStreamedMusicMP1::Play(CStateManager&) {
  const CStreamAudioManager::ESoftwareChannel channel = ChannelFor(mLoop);
  const int volume = mVolume;
  const CObjectId area = CStreamAudioManager::GetAreaAssetId();
  CStreamAudioManager::PlaySoftwareAudio(channel, mFileName, area, mFadeIn, mFadeOut, uchar(volume), mMusic);
}

void CScriptStreamedMusicMP1::Stop(CStateManager&) {
  CStreamAudioManager::StopSoftwareAudio(ChannelFor(mLoop), mFileName);
}

void CScriptStreamedMusicMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_Play:
    if (GetActive()) {
      Play(mgr);
    }
    break;
  case kSM_Stop:
    if (GetActive()) {
      Stop(mgr);
    }
    break;
  case kSM_Deactivate:
    Stop(mgr);
    break;
  case kSM_Increment:
    CStreamAudioManager::FadeInSoftwareAudio(ChannelFor(mLoop), mFadeIn);
    break;
  case kSM_Decrement:
    CStreamAudioManager::FadeOutSoftwareAudio(ChannelFor(mLoop), mFadeOut);
    break;
  case kSM_Deleted:
    mSound.clear();
    break;
  default:
    break;
  }
}

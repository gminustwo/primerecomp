#include "MetroidPrime/ScriptObjects/CScriptSoundMP1.hpp"

#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/algorithm.hpp"

bool CScriptSoundMP1::sFirstInFrame = false;

static inline uchar clamp_volume(short volume, short max) {
  const short top = volume < max ? volume : max;
  return uchar(top < 0 ? 0 : top);
}

CScriptSoundMP1::CScriptSoundMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CObjectId& sound,
                                 float maxDistance, float distanceCompensation, float startDelay, int minVolume,
                                 int volume, int volumeSpread, int priority, int pan, int panSpread, bool looped,
                                 bool nonEmitter, bool autoStart, bool occlusionTest, bool acoustics, bool worldSound,
                                 bool allowDuplicates, int pitch, NAudioManager::EBooleanOverride a,
                                 NAudioManager::EBooleanOverride b, bool makesNoise)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_NoStepLogic), CActorParametersMP1(), kInvalidUniqueId)
, mOcclusionTimer(0.f)
, mMaxVolume(0)
, mCurrentVolume(0)
, mVolumeStep(0)
, mStartDelay(startDelay)
, mSoundId(sound)
, mMaxDistance(maxDistance)
, mDistanceCompensation(distanceCompensation)
, mMinVolume(minVolume)
, mVolume(volume)
, mVolumeSpread(volumeSpread)
, mPriority(priority)
, mPan(pan)
, mPanSpread(panSpread)
, mPitch(pitch + 0x2000)
, x240_(a)
, x244_(b)
, mPlayRequested(false)
, mLooped(looped)
, mNonEmitter(nonEmitter)
, mAutoStart(autoStart)
, mOcclusionTest(occlusionTest)
, mAcoustics(acoustics)
, mWorldSound(worldSound)
, mSelfFree(false)
, mAllowDuplicates(allowDuplicates)
, mProcessedThisFrame(false)
, mMakesNoise(makesNoise) {
  SetRenderActive(false);
  SetCallTouch(false);
  SetUseInSortedLists(false);
  if (mWorldSound && !mNonEmitter) {
    mWorldSound = false;
  }
  if (mWorldSound && !mLooped) {
    mWorldSound = false;
  }
  if (sound != CObjectId::Invalid()) {
    mSound = TOptionalToken< CAudioSoundEffect >::GetObjLocked(*gpResourceStore, sound,
                                                              GetOwnerGOC()->EntityGOC()->GetAreaAssetId());
  }
}

CScriptSoundMP1::~CScriptSoundMP1() {}

void* CScriptSoundMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptSoundMP1) {
    return const_cast< CScriptSoundMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}

void CScriptSoundMP1::PreThink(float dt, CStateManager& mgr) {
  CActorMP1::PreThink(dt, mgr);
  sFirstInFrame = true;
  mProcessedThisFrame = false;
}

void CScriptSoundMP1::Think(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mSelfFree && (!GetActive() || mLooped || !mAutoStart)) {
    logic.DeleteObjectRequest(GetUniqueId());
    return;
  }
  if (!GetActive()) {
    return;
  }

  if (!mLooped && mAutoStart && !mPlayRequested && mHandle.IsValid() && !mHandle.IsPlaying()) {
    logic.DeleteObjectRequest(GetUniqueId());
  }

  if (mHandle.IsValid() && !mNonEmitter && mOcclusionTest) {
    if (mOcclusionTimer <= 0.f && sFirstInFrame) {
      sFirstInFrame = false;
      short volume = short(int(mVolume * GetOccludedVolumeAmount(GetTranslation(), mgr)));
      if (volume < mMinVolume) {
        volume = mMinVolume;
      }
      if (mMaxVolume != volume) {
        mMaxVolume = volume;
        mVolumeStep = (mMaxVolume - mCurrentVolume) / 30;
        if (mVolumeStep == 0) {
          mVolumeStep = mCurrentVolume < mMaxVolume ? 1 : -1;
        }
      }
      mOcclusionTimer = 0.5f;
    } else {
      mOcclusionTimer -= dt;
    }

    if (mCurrentVolume != mMaxVolume) {
      mCurrentVolume += mVolumeStep;
      if (mVolumeStep > 0 && mCurrentVolume > mMaxVolume) {
        mCurrentVolume = mMaxVolume;
      }
      if (mVolumeStep < 0 && mCurrentVolume < mMaxVolume) {
        mCurrentVolume = mMaxVolume;
      }
    }
  }

  if (!mNonEmitter && mHandle.IsValid()) {
    mHandle.SetTransform(GetTransform());
    mHandle.SetVolume(NMP1AudioUtils::ConvertVolume(clamp_volume(mCurrentVolume, 0xff)));
  }

  if (mPlayRequested) {
    mStartDelay -= dt;
    if (mStartDelay <= 0.f) {
      mPlayRequested = false;
      PlaySound(mgr);
    }
  }
  if (mPitch != 0x2000 && mHandle.IsValid()) {
    mHandle.SetPitchBend(NAxal::ConvertMIDIBendToNormalized(mPitch));
  }
}

float CScriptSoundMP1::GetOccludedVolumeAmount(const CVector3f& pos, const CStateManager& mgr) { return 1.f; }

void CScriptSoundMP1::PlaySound(CStateManager& mgr) {
  if (!mSound.valid() || mProcessedThisFrame) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (!mAllowDuplicates && mHandle.IsAllocated()) {
    return;
  }

  int volumeOffset = 0;
  int panOffset = 0;
  if (mgr.GetScriptMsgsAllowed()) {
    CRandom16& random = Area()->Random();
    if (mVolumeSpread > 0) {
      volumeOffset = random.Next() % (mVolumeSpread * 2) - mVolumeSpread;
    }
    if (mPanSpread > 0) {
      panOffset = random.Next() % (mPanSpread * 2) - mPanSpread;
    }
  }
  mProcessedThisFrame = true;
  if (mHandle.IsValid()) {
    mHandle.Stop();
    mHandle.SetNull();
  }

  NAudioManager::SSoundParameters parms;
  parms.mAreaAssetId = GetOwnerGOC()->EntityGOC()->GetAreaAssetId();
  parms.mOwnerId = NMP1AudioUtils::CSfxManager::GetEmitterId(*GetOwnerGOC());
  parms.x2c_ = NAxal::ConvertMIDIBendToNormalized(mPitch);
  parms.x74_ = x240_;
  parms.x78_ = x244_;
  if (mNonEmitter) {
    CWorldMP1* const world = logic.GetWorld();
    if (mWorldSound && world->IsPersistentSound(mSoundId)) {
      return;
    }
    const float volume = NMP1AudioUtils::ConvertVolume(clamp_volume(mVolume + volumeOffset, 0x7f));
    const uchar pan = clamp_volume(mPan + panOffset, 0x7f);
    parms.x24_ = volume;
    if (pan == 0) {
      parms.x30_ = -1.f;
    } else if (pan == 0x7f) {
      parms.x30_ = 1.f;
    } else if (pan == 0x40) {
      parms.x30_ = 0.f;
    } else {
      parms.x30_ = (pan - 0x40) * (1.f / 64.f);
    }
    if (mAcoustics) {
      parms.mRoutingMode = NAudioManager::kRM_Unknown2;
      parms.x24_ = volume * 2.f;
    } else {
      parms.mRoutingMode = NAudioManager::kRM_Unknown0;
    }
    mHandle = (*mSound)->Play(parms);
    if (mWorldSound) {
      world->AddPersistentSound(mSoundId, mHandle);
    }
  } else {
    const float amount = mOcclusionTest ? GetOccludedVolumeAmount(GetTranslation(), mgr) : 1.f;
    mMaxVolume = short(int(short(mVolume + volumeOffset) * amount));
    mCurrentVolume = mMaxVolume;
    parms.mRoutingMode = NAudioManager::kRM_Unknown4;
    parms.x24_ = NMP1AudioUtils::ConvertVolume(clamp_volume(mCurrentVolume, 0xff));
    parms.mTransform = GetTransform();
    parms.x40_ = GetScale().Magnitude();
    mHandle = (*mSound)->Play(parms);
    mHandle.Set3DMinMaxDistance(0.f, mMaxDistance, mDistanceCompensation * -0.2f);
  }
}

void CScriptSoundMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_Registered:
    if (GetActive() && mAutoStart) {
      mPlayRequested = true;
    }
    mSelfFree = GetOwnerGOC()->EntityGOC()->IsGenerated();
    break;
  case kSM_Play:
    if (GetActive()) {
      PlaySound(mgr);
    }
    break;
  case kSM_Stop:
    if (GetActive()) {
      StopSound(mgr);
    }
    break;
  case kSM_Deactivate:
    StopSound(mgr);
    break;
  case kSM_Activate:
    if (mAutoStart) {
      mPlayRequested = true;
    }
    break;
  case kSM_Deleted:
    if (!mWorldSound && mHandle.IsValid()) {
      mHandle.ForceStop();
      mHandle.SetNull();
    }
    break;
  default:
    break;
  }
}

void CScriptSoundMP1::StopSound(CStateManager& mgr) {
  mPlayRequested = false;
  if (mWorldSound && mNonEmitter) {
    GameLogicMP1(mgr).GetWorld()->StopPersistentSound(mSoundId);
    mHandle.SetNull();
  } else if (mHandle.IsValid()) {
    mHandle.Stop();
    mHandle.SetNull();
  }
}

void CScriptSoundMP1::AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const {}

void CScriptSoundMP1::UpdateMaxAudibleDistance(float maxDistance, float distanceCompensation) {
  mMaxDistance = maxDistance;
  mDistanceCompensation = distanceCompensation;
  if (mHandle.IsValid()) {
    mHandle.Set3DMinMaxDistance(0.f, mMaxDistance, mDistanceCompensation * -0.2f);
  }
}

void CScriptSoundMP1::UpdatePitch(int pitch) {
  mPitch = pitch + 0x2000;
  if (mHandle.IsValid()) {
    mHandle.SetPitchBend(NAxal::ConvertMIDIBendToNormalized(mPitch));
  }
}

void CScriptSoundMP1::UpdateVolume(int minVolume, int volume, int volumeSpread) {
  const int change = volume - mVolume;
  mMinVolume = minVolume;
  mVolume = volume;
  mVolumeSpread = volumeSpread;
  mMaxVolume = rstl::max_val< int >(mMinVolume, mMaxVolume + change);
  mCurrentVolume = rstl::max_val< int >(mMinVolume, mCurrentVolume + change);
  if (mHandle.IsValid()) {
    mHandle.SetVolume(NMP1AudioUtils::ConvertVolume(clamp_volume(mCurrentVolume, 0xff)));
  }
}

void CScriptSoundMP1::InstallAudioEmitter() {
  if (mMakesNoise) {
    CActorMP1::InstallAudioEmitter();
  }
}

void CScriptSoundMP1::RemoveAudioEmitter() {
  if (mMakesNoise) {
    CActorMP1::RemoveAudioEmitter();
  }
}

float CScriptSoundMP1::GetAudioEmitterRadius() const { return 0.f; }

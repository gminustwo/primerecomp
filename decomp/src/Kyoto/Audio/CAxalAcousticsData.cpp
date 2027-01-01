#include "Kyoto/Audio/CAxalAcousticsData.hpp"

#include "Kyoto/Audio/CAxalSubMixCPUEffect.hpp"
#include "Kyoto/Audio/CAxalSubMixDSPEffect.hpp"
#include "Kyoto/Audio/CAxalSystem.hpp"
#include "Kyoto/Audio/CAxalVoice.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/algorithm.hpp"

static const float kFadeSpeed = 4.f; // a quarter second from nothing to all
static const uint kNumChannels = 6;

CAxalAcousticsData::CAxalAcousticsData(uint id, float returnLevel, const NAxal::SAcousticBounds& bounds,
                                       NAxal::EAudioEffectSplineType splineType,
                                       const NAxal::SChannelContribution& contribution,
                                       NAxal::EEffectProcessor processor)
: mType(NAxal::kET_None)
, mProcessor(processor)
, mReturnLevel(NAxal::ConvertDbToSaturatedScale(returnLevel))
, mId(id)
, mBounds(bounds)
, mContribution(contribution)
, mSplineType(splineType)
, mInstalledProcessor(NAxal::kEP_None)
, mFade(0.f)
, mLastLevel(0.f)
, mProgress(0.f)
, mFadeState(kFS_In) {}

CAxalAcousticsData::~CAxalAcousticsData() {}

bool CAxalAcousticsData::IsEffectInstalled(NAxal::EEffectType type) const {
  return mEffect.get() != nullptr && mType == type;
}

void CAxalAcousticsData::InstallEffect(CAxalSystem& system, NAxal::EEffectType type,
                                       NAxal::EEffectProcessor processor) {
  mType = type;
  if (type == NAxal::kET_Compressor) {
    processor = NAxal::kEP_CPU;
  } else if (processor == NAxal::kEP_Any) {
    processor = system.IsDSPAvailable() ? NAxal::kEP_DSP : NAxal::kEP_CPU;
  }
  mInstalledProcessor = processor;
  if (processor == NAxal::kEP_CPU) {
    IAllocator* const allocator = system.GetSystemPoolAllocator();
    mEffect.reset(NEW CAxalSubMixCPUEffect(mContribution, allocator));
  } else {
    IAllocator* const allocator = system.GetSystemPoolAllocator();
    mEffect.reset(NEW CAxalSubMixDSPEffect(mContribution, allocator));
  }
}

bool CAxalAcousticsData::InitEffect(CAxalSystem& system, const NAxal::SAcousticEffectsProperties& properties) {
  if (!IsEffectInstalled(properties.mType)) {
    InstallEffect(system, properties.mType, mProcessor);
    uint count = 0;
    switch (properties.mType) {
    case NAxal::kET_Reverb:
      count = mEffect->AddEffect(system, properties.mReverb);
      break;
    case NAxal::kET_ReverbI3DL2:
      count = mEffect->AddEffect(system, properties.mReverbI3DL2);
      break;
    case NAxal::kET_Delay:
      count = mEffect->AddEffect(system, properties.mDelay);
      break;
    case NAxal::kET_Filter:
      count = mEffect->AddEffect(system, properties.mFilter);
      break;
    case NAxal::kET_Compressor:
      count = mEffect->AddEffect(system, properties.mCompressor);
      break;
    case NAxal::kET_ReverbField:
      count = mEffect->AddEffect(system, properties.mReverbField);
      break;
    case NAxal::kET_SoundLevelMeter:
      count = mEffect->AddEffect(system, properties.mSoundLevelMeter);
      break;
    case NAxal::kET_Limiter:
      count = mEffect->AddEffect(system, properties.mLimiter);
      break;
    default:
      break;
    }
    return count != 0;
  }

  switch (properties.mType) {
  case NAxal::kET_Reverb:
    mEffect->UpdateEffect(1, properties.mReverb);
    break;
  case NAxal::kET_ReverbI3DL2:
    mEffect->UpdateEffect(1, properties.mReverbI3DL2);
    break;
  case NAxal::kET_Delay:
    mEffect->UpdateEffect(1, properties.mDelay);
    break;
  case NAxal::kET_Filter:
    mEffect->UpdateEffect(1, properties.mFilter);
    break;
  case NAxal::kET_Compressor:
    mEffect->UpdateEffect(1, properties.mCompressor);
    break;
  case NAxal::kET_ReverbField:
    mEffect->UpdateEffect(1, properties.mReverbField);
    break;
  case NAxal::kET_SoundLevelMeter:
    mEffect->UpdateEffect(1, properties.mSoundLevelMeter);
    break;
  case NAxal::kET_Limiter:
    mEffect->UpdateEffect(1, properties.mLimiter);
    break;
  default:
    break;
  }
  mEffect->SendAllProperties();
  return true;
}

bool CAxalAcousticsData::InitChainHead(CAxalSystem& system) {
  InstallEffect(system, NAxal::kET_None, mProcessor);
  return true;
}

uint CAxalAcousticsData::AppendEffect(CAxalSystem& system, const NAxal::SAcousticEffectsProperties& properties) {
  if (mEffect.get() == nullptr) {
    return 0;
  }
  switch (properties.mType) {
  case NAxal::kET_Reverb:
    return mEffect->AddEffect(system, properties.mReverb);
  case NAxal::kET_ReverbI3DL2:
    return mEffect->AddEffect(system, properties.mReverbI3DL2);
  case NAxal::kET_Delay:
    return mEffect->AddEffect(system, properties.mDelay);
  case NAxal::kET_Filter:
    return mEffect->AddEffect(system, properties.mFilter);
  case NAxal::kET_Compressor:
    return mEffect->AddEffect(system, properties.mCompressor);
  case NAxal::kET_ReverbField:
    return mEffect->AddEffect(system, properties.mReverbField);
  case NAxal::kET_SoundLevelMeter:
    return mEffect->AddEffect(system, properties.mSoundLevelMeter);
  case NAxal::kET_Limiter:
    return mEffect->AddEffect(system, properties.mLimiter);
  default:
    return 0;
  }
}

void CAxalAcousticsData::SetEffectMuted(uint index, bool muted) {
  if (mEffect.get() != nullptr) {
    mEffect->SetEffectMuted(index, muted);
  }
}

void CAxalAcousticsData::UpdateI3DL2Reverb(uint index, const NAxal::SReverbI3DL2Properties& properties) {
  if (mEffect.get() != nullptr) {
    mEffect->UpdateEffect(index, properties);
    mEffect->SendAllProperties();
  }
}

float CAxalAcousticsData::ReadSoundLevelMeter(uint index) {
  if (mEffect.get() != nullptr) {
    return mEffect->ReadSoundLevel(index);
  }
  return 0.f;
}

void CAxalAcousticsData::Begin(CAxalSystem& system, float progress) {
  mLastLevel = 0.f;
  mProgress = progress;
  BeginInternal(system);
}

void CAxalAcousticsData::BeginInternal(CAxalSystem& system) {
  if (mEffect.get() != nullptr) {
    if (mEffect->Init(system, mId, kNumChannels, mReturnLevel, 1.f, mProgress)) {
      mEffect->Begin(system);
    } else {
      ShutdownInternal(system);
    }
  }
}

void CAxalAcousticsData::FadeOut(CAxalSystem& system) { mFadeState = kFS_Out; }

void CAxalAcousticsData::ProcessFadeAndShutdown(CAxalSystem& system, float dt, bool* finished) {
  switch (mFadeState) {
  case kFS_In:
    mFade = CMath::NeonMin(mFade + dt * kFadeSpeed, 1.f);
    break;
  case kFS_Out:
    mFade -= dt * kFadeSpeed;
    if (mFade > 0.f) {
      break;
    }
    mFade = 0.f;
    if (mEffect.get() != nullptr) {
      mEffect->End(system);
    }
    mFadeState = kFS_Ending;
    // fall through
  case kFS_Ending:
    if (mEffect.get() != nullptr && !mEffect->HasEnded(system)) {
      break;
    }
    mFadeState = kFS_Ended;
    // fall through
  case kFS_Ended:
    if (finished != nullptr) {
      *finished = true;
    }
    break;
  }
}

void CAxalAcousticsData::Update(CAxalSystem& system, bool audible, float level, float progress) {
  const float target = audible ? mFade * level : 0.f;
  if (target != mLastLevel) {
    if (mEffect.get() != nullptr) {
      mEffect->SetReturnLevel(system, target);
    }
    mLastLevel = target;
  }
  if (mProgress != progress) {
    if (mEffect.get() != nullptr) {
      mEffect->Update(system, progress);
    }
    mProgress = progress;
  }
}

void CAxalAcousticsData::SetReturnVolume_dB(CAxalSystem& system, float volume) {
  if (mEffect.get() != nullptr) {
    mReturnLevel = NAxal::ConvertDbToSaturatedScale(volume);
    mEffect->SetReturnVolume(mReturnLevel);
  }
}

void CAxalAcousticsData::SetChannelContributions(CAxalSystem& system,
                                                 const NAxal::SChannelContribution& contribution) {
  if (mEffect.get() != nullptr) {
    mEffect->SetChannelContributions(system, contribution);
  }
}

void CAxalAcousticsData::ResetReturnLevel(CAxalSystem& system) {
  if (mEffect.get() != nullptr) {
    mEffect->SetReturnLevel(system, mLastLevel);
  }
}

void CAxalAcousticsData::AuxUpdate() {
  if (mEffect.get() != nullptr) {
    mEffect->AuxUpdate();
  }
}

void CAxalAcousticsData::Cancel() {
  mEffect.reset();
  mInstalledProcessor = NAxal::kEP_None;
}

void CAxalAcousticsData::End(CAxalSystem& system) {
  if (mEffect.get() != nullptr) {
    mEffect->End(system);
    mFadeState = kFS_Ending;
  }
}

void CAxalAcousticsData::Kill(CAxalSystem& system) {
  if (mEffect.get() != nullptr) {
    mEffect->End(system);
  }
  ShutdownInternal(system);
}

void CAxalAcousticsData::ShutdownInternal(CAxalSystem& system) {
  mEffect.reset();
  mInstalledProcessor = NAxal::kEP_None;
}

bool CAxalAcousticsData::AdjustFadeForBounds(const rstl::optional_object< CVector3f >& position,
                                             const CTransform4f& listener, CAxalAcousticFade& fade) const {
  if (mBounds.mMode != NAxal::SAcousticBounds::kM_Shapes) {
    return true;
  }
  const CVector3f point = position.valid() ? *position : listener.GetTranslation();
  float amount;
  if (mCrossfadeShape.IsPointInside(point)) {
    amount = mCrossfadeShape.GetProgression(point);
    if (mCrossfadeSpline.GetKnots().size() != 0) {
      amount = mCrossfadeSpline.EvaluateAt(amount, nullptr);
    }
  } else {
    if (mBounds.FindCollisionShape(point) == nullptr) {
      return false;
    }
    amount = mBounds.GetFadeForPosition(point);
  }
  if (amount > 0.f) {
    fade.mWet = NAxal::LogFadeDb(fade.mWet, amount);
    fade.mDry = NAxal::LogFadeRelativeDb(fade.mDry, amount);
    return true;
  }
  return false;
}

float CAxalAcousticsData::DistanceInside(const CVector3f& listener) const {
  if (mBounds.mMode != NAxal::SAcousticBounds::kM_Shapes) {
    return 1.f;
  }
  const CVector3f* axis;
  switch (mSplineType) {
  case NAxal::kAEST_AlongLeft:
    axis = &CVector3f::skLeftVector;
    break;
  case NAxal::kAEST_AlongDown:
    axis = &CVector3f::skDownVector;
    break;
  case NAxal::kAEST_AlongUp:
    axis = &CVector3f::skUpVector;
    break;
  default:
    return 0.f;
  }
  float distance = 0.f;
  for (const NAxal::SAcousticShape& shape : mBounds.mUsageShapes) {
    if (shape.IsPointInside(listener)) {
      const float inside = CVector3f::Dot(*axis, shape.NormalizedDistanceInside(listener, shape.GetExtents()));
      distance = rstl::max_val(inside, distance);
    }
  }
  return distance;
}

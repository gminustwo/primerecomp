#include "MetroidPrime/Cameras/CCameraShakerData.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraShakerData.hpp"
#include "libm.h"
#include "rstl/algorithm.hpp"
#include "rstl/reserved_vector.hpp"

const float CCameraShakerData::skMinimumShakerAmplitudeForAudio = 0.22f;

CCameraShakerData::CCameraShakerData(const SLdrCameraShakerData& data, const SLdrCameraShakerEnvelope& rumble,
                                     const CObjectId& area, TUniqueId owner, TUniqueId rumbleEmitter,
                                     const CVector3f& position)
: mOwnerId(owner)
, mFlags(uint(data.mCameraShakerFlags.x0_) | data.mCameraShakerFlags.x1_ << 1 | data.mCameraShakerFlags.x2_ << 2 |
         data.mCameraShakerFlags.x3_ << 3 | data.mCameraShakerFlags.x4_ << 4 | data.mCameraShakerFlags.x5_ << 5 |
         data.mCameraShakerFlags.x6_ << 6 | data.mCameraShakerFlags.x7_ << 7 | data.mCameraShakerFlags.x8_ << 8 |
         data.mCameraShakerFlags.x9_ << 9 | data.mCameraShakerFlags.xa_ << 10 | data.mCameraShakerFlags.xb_ << 11 |
         data.mCameraShakerFlags.xc_ << 12)
, mDuration(data.x18c_)
, mRadius(data.x188_)
, mPosition(position)
, mUserEvent(kFirstUserEvent + int(data.x190_))
, mShakeX(SLdrCameraShakerEnvelope::MakeCopy(data.x10_))
, mShakeZ(SLdrCameraShakerEnvelope::MakeCopy(data.x100_))
, mShakeY(SLdrCameraShakerEnvelope::MakeCopy(data.x88_))
, mRumble(SLdrCameraShakerEnvelope::MakeCopy(rumble))
, mRumbleEmitterId(rumbleEmitter)
, mSFXId(data.x178_)
, mAreaAssetId(area)
, mMaxShake(0.f)
, mSFXFadeTime(data.x18c_)
, mSFXStartTime(0.f) {
  if (!Is(kF_KeepDuration)) {
    mDuration = mShakeX.x0_.GetMaxTime();
    mDuration = CMath::FastMax(mDuration, mShakeX.x38_.GetMaxTime());
    mDuration = CMath::FastMax(mDuration, mShakeY.x0_.GetMaxTime());
    mDuration = CMath::FastMax(mDuration, mShakeY.x38_.GetMaxTime());
    mDuration = CMath::FastMax(mDuration, mShakeZ.x0_.GetMaxTime());
    mDuration = CMath::FastMax(mDuration, mShakeZ.x38_.GetMaxTime());
    mDuration = CMath::FastMax(mDuration, mRumble.x0_.GetMaxTime());
    mDuration = CMath::FastMax(mDuration, mRumble.x38_.GetMaxTime());
  }
  mMaxShake = CalculateMaxShake();
}

float CCameraShakerData::CalculateMaxShake() const {
  const float x = mShakeX.x0_.FindMaximumAmplitude().second;
  const float y = mShakeY.x0_.FindMaximumAmplitude().second;
  const float z = mShakeZ.x0_.FindMaximumAmplitude().second;
  const float rumble = mRumble.x0_.FindMaximumAmplitude().second;
  return CMath::FastMax(CMath::FastMax(CMath::FastMax(x, y), z), rumble);
}

CCameraShakerData CCameraShakerData::MakeCopy(const CCameraShakerData& from) {
  CCameraShakerData result;
  result.mOwnerId = from.mOwnerId;
  result.mFlags = from.mFlags;
  result.mDuration = from.mDuration;
  result.mRadius = from.mRadius;
  result.mPosition = from.mPosition;
  result.mUserEvent = from.mUserEvent;
  result.mShakeX = SLdrCameraShakerEnvelope::MakeCopy(from.mShakeX);
  result.mShakeZ = SLdrCameraShakerEnvelope::MakeCopy(from.mShakeZ);
  result.mShakeY = SLdrCameraShakerEnvelope::MakeCopy(from.mShakeY);
  result.mRumble = SLdrCameraShakerEnvelope::MakeCopy(from.mRumble);
  result.mRumbleEmitterId = from.mRumbleEmitterId;
  result.mSFXId = from.mSFXId;
  result.mAreaAssetId = from.mAreaAssetId;
  result.mMaxShake = from.mMaxShake;
  result.mSFXFadeTime = from.mSFXFadeTime;
  result.mSFXStartTime = from.mSFXStartTime;
  return result;
}

void CCameraShakerData::CalculateSFXTimes() {
  mSFXStartTime = CalculateSFXStartTime(skMinimumShakerAmplitudeForAudio);
  mSFXFadeTime = CalculateSFXFadeTime(skMinimumShakerAmplitudeForAudio);
}

// When the first of the curves gets that strong.
float CCameraShakerData::CalculateSFXStartTime(float amplitude) const {
  float time = -1.f;
  rstl::reserved_vector< float, 4 > times;
  if (mShakeX.x0_.FindFirstSolution(amplitude, time)) {
    times.push_back(time);
  }
  if (mShakeY.x0_.FindFirstSolution(amplitude, time)) {
    times.push_back(time);
  }
  if (mShakeZ.x0_.FindFirstSolution(amplitude, time)) {
    times.push_back(time);
  }
  if (mRumble.x0_.FindFirstSolution(amplitude, time)) {
    times.push_back(time);
  }
  rstl::sort(times.begin(), times.end());
  for (int i = 0; i < times.size(); ++i) {
    if (times[i] >= 0.f) {
      return times[i];
    }
  }
  return 0.f;
}

// When the last of the curves is no longer that strong.
float CCameraShakerData::CalculateSFXFadeTime(float amplitude) const {
  float x = -1.f;
  float y = -1.f;
  float z = -1.f;
  float rumble = -1.f;
  mShakeX.x0_.FindLastSolution(amplitude, x);
  mShakeY.x0_.FindLastSolution(amplitude, y);
  mShakeZ.x0_.FindLastSolution(amplitude, z);
  mRumble.x0_.FindLastSolution(amplitude, rumble);
  const float last = CMath::FastMax(CMath::FastMax(CMath::FastMax(x, y), z), rumble);
  return last < 0.f ? mDuration : last;
}

// The first curve is the strength, the second one the time a swing takes.
float CCameraShakerData::EvaluateEnvelope(const SLdrCameraShakerEnvelope& envelope, float time) const {
  switch (envelope.mCameraShakeShape) {
  case 0: {
    const float period = envelope.x38_.EvaluateAt(time, nullptr);
    if (!(__builtin_fabsf(period) < 0.00001f)) {
      const float angle = fmodf(time, period) / period * (2.f * CMath::skPi);
      return envelope.x0_.EvaluateAt(time, nullptr) * sinf(angle);
    }
    return 0.f;
  }
  case 1: {
    const float period = envelope.x38_.EvaluateAt(time, nullptr);
    if (!(__builtin_fabsf(period) < 0.00001f)) {
      const float amplitude = envelope.x0_.EvaluateAt(time, nullptr);
      const float phase = fmodf(time, period) / period;
      if (phase <= 0.25f) {
        return amplitude * CMath::Clamp(-1.f, phase * 4.f, 1.f);
      }
      if (phase <= 0.75f) {
        return amplitude - (amplitude + amplitude) * CMath::Clamp(-1.f, (phase - 0.25f) * 2.f, 1.f);
      }
      return amplitude * CMath::Clamp(-1.f, (phase - 0.75f) * 4.f, 1.f) - amplitude;
    }
    return 0.f;
  }
  case 2:
    return envelope.x0_.EvaluateAt(time, nullptr);
  }
  return 0.f;
}

CCameraShakerData::SShake CCameraShakerData::EvaluateShake(float time) const {
  time = CMath::Clamp(0.f, time, mDuration);
  if (Is(kF_AmplitudeOnly)) {
    const float x = mShakeX.x0_.EvaluateAt(time, nullptr);
    const float z = mShakeZ.x0_.EvaluateAt(time, nullptr);
    const float y = mShakeY.x0_.EvaluateAt(time, nullptr);
    const float rumble = mRumble.x0_.EvaluateAt(time, nullptr);
    return SShake{CVector3f(x, y, z), rumble};
  }
  const float x = EvaluateEnvelope(mShakeX, time);
  const float z = EvaluateEnvelope(mShakeZ, time);
  const float y = EvaluateEnvelope(mShakeY, time);
  const float rumble = EvaluateEnvelope(mRumble, time);
  return SShake{CVector3f(x, y, z), rumble};
}

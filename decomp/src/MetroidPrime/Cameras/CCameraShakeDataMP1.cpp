#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"

#include "libm.h"

using namespace NCameraShakeDataMP1;

static const float kPi = 3.1415927f;

static const CCameraShakeEnvelope skRecoilAM(0, 0.f, 0.f, 0.3f, -1.f);
static const CCameraShakeEnvelope skHeavyRecoilAM(0, 0.f, 0.f, 0.3f, -2.f);
static const CCameraShakeEnvelope skRecoilFM(1, 0.f, 0.f, 0.05f, 0.3f);
static const CCameraShakeEnvelope skHeavyRecoilFM(1, 0.f, 0.f, 0.05f, 0.5f);

CCameraShakeDataMP1 CCameraShakeDataMP1::skSoftRecoil = CreateNoOverrideShakeData(
    0, 0.3f, CVector3f::skZeroVector, 100.f, CCameraShakeAxisData::NoMotion(),
    CCameraShakeAxisData(1, skRecoilAM, skRecoilFM), CCameraShakeAxisData::NoMotion());

CCameraShakeDataMP1 CCameraShakeDataMP1::skHardRecoil = CreateNoOverrideShakeData(
    0, 0.3f, CVector3f::skZeroVector, 100.f, CCameraShakeAxisData::NoMotion(),
    CCameraShakeAxisData(1, skHeavyRecoilAM, skHeavyRecoilFM), CCameraShakeAxisData::NoMotion());

CCameraShakeDataMP1 CCameraShakeDataMP1::CreateNoOverrideShakeData(
    uint flags, float duration, const CVector3f& sfxPos, float sfxDist,
    const CCameraShakeAxisData& shakerX, const CCameraShakeAxisData& shakerY,
    const CCameraShakeAxisData& shakerZ) {
  return CCameraShakeDataMP1(flags, duration, sfxPos, sfxDist, shakerX, shakerY, shakerZ,
                             kOT_Invalid, kROD_FromPosition, -1.f, -1.f, -1.f, -1.f, -1.f, -1.f, -1.f, -1.f);
}

CCameraShakeAxisData CCameraShakeAxisData::NoMotion() {
  return CCameraShakeAxisData(0, CCameraShakeEnvelope::NoMotion(), CCameraShakeEnvelope::NoMotion());
}

CCameraShakeDataMP1 CCameraShakeDataMP1::SoftHorizShake(float duration, float magnitude) {
  const CCameraShakeEnvelope amX(0, 0.f, 0.f, duration, magnitude);
  const CCameraShakeEnvelope fmX(1, 0.f, 0.f, 0.5f * duration, 3.f);
  return CreateNoOverrideShakeData(0, duration, CVector3f::skZeroVector, 100.f,
                                   CCameraShakeAxisData(1, amX, fmX),
                                   CCameraShakeAxisData::NoMotion(),
                                   CCameraShakeAxisData::NoMotion());
}

CCameraShakeDataMP1 CCameraShakeDataMP1::SoftVertShake(float duration, float magnitude) {
  const CCameraShakeEnvelope amZ(0, 0.25f * duration, 0.f, 0.25f * duration, magnitude);
  const CCameraShakeEnvelope fmZ(1, 0.f, 0.f, 0.5f * duration, 0.3f);
  return CreateNoOverrideShakeData(0, duration, CVector3f::skZeroVector, 100.f,
                                   CCameraShakeAxisData::NoMotion(),
                                   CCameraShakeAxisData::NoMotion(),
                                   CCameraShakeAxisData(1, amZ, fmZ));
}

CCameraShakeDataMP1 CCameraShakeDataMP1::SoftBothAxesShake(float duration, float magnitude) {
  const CCameraShakeEnvelope amX(0, 0.15f * duration, 0.f, 0.25f * duration, magnitude);
  const CCameraShakeEnvelope fmX(1, 0.f, 0.f, 0.4f * duration, 0.3f);
  const CCameraShakeEnvelope amZ(0, 0.25f * duration, 0.f, 0.25f * duration, magnitude);
  const CCameraShakeEnvelope fmZ(1, 0.f, 0.f, 0.5f * duration, 0.5f);
  return CreateNoOverrideShakeData(0, duration, CVector3f::skZeroVector, 100.f,
                                   CCameraShakeAxisData(1, amX, fmX),
                                   CCameraShakeAxisData::NoMotion(),
                                   CCameraShakeAxisData(1, amZ, fmZ));
}

CCameraShakeDataMP1 CCameraShakeDataMP1::HardHorizShake(float duration, float magnitude) {
  const CCameraShakeEnvelope amX(0, 0.25f * duration, 0.f, 0.75f * duration, magnitude);
  const CCameraShakeEnvelope fmX(1, 0.f, 0.f, 0.5f * duration, 2.f);
  return CreateNoOverrideShakeData(0, duration, CVector3f::skZeroVector, 100.f,
                                   CCameraShakeAxisData(1, amX, fmX),
                                   CCameraShakeAxisData::NoMotion(),
                                   CCameraShakeAxisData::NoMotion());
}

CCameraShakeDataMP1 CCameraShakeDataMP1::HardVertShake(float duration, float magnitude) {
  const CCameraShakeEnvelope amZ(0, 0.25f * duration, 0.f, 0.75f * duration, magnitude);
  const CCameraShakeEnvelope fmZ(1, 0.f, 0.f, 0.5f * duration, 2.f);
  return CreateNoOverrideShakeData(0, duration, CVector3f::skZeroVector, 100.f,
                                   CCameraShakeAxisData::NoMotion(),
                                   CCameraShakeAxisData::NoMotion(),
                                   CCameraShakeAxisData(1, amZ, fmZ));
}

CCameraShakeDataMP1 CCameraShakeDataMP1::HardBothAxesShake(float duration, float magnitude) {
  const CCameraShakeEnvelope amX(0, 0.15f * duration, 0.f, 0.85f * duration, magnitude);
  const CCameraShakeEnvelope fmX(1, 0.f, 0.f, 0.4f * duration, 1.5f);
  const CCameraShakeEnvelope amZ(0, 0.25f * duration, 0.f, 0.75f * duration, magnitude);
  const CCameraShakeEnvelope fmZ(1, 0.f, 0.f, 0.5f * duration, 2.f);
  return CreateNoOverrideShakeData(0, duration, CVector3f::skZeroVector, 100.f,
                                   CCameraShakeAxisData(1, amX, fmX),
                                   CCameraShakeAxisData::NoMotion(),
                                   CCameraShakeAxisData(1, amZ, fmZ));
}

CCameraShakeDataMP1 CCameraShakeDataMP1::SoftHorizShakeDistance(float duration, float magnitude,
                                                                float distance, CVector3f pos) {
  CCameraShakeDataMP1 data = SoftHorizShake(duration, magnitude);
  data.SetAttenuation(distance, pos);
  return data;
}

void CCameraShakeDataMP1::SetAttenuation(float distance, CVector3f pos) {
  mFlags |= kF_UseDistance;
  mSfxDist = distance;
  mSfxPos = pos;
}

CCameraShakeDataMP1 CCameraShakeDataMP1::SoftVertShakeDistance(float duration, float magnitude,
                                                               float distance, CVector3f pos) {
  CCameraShakeDataMP1 data = SoftVertShake(duration, magnitude);
  data.SetAttenuation(distance, pos);
  return data;
}

CCameraShakeDataMP1 CCameraShakeDataMP1::HardHorizShakeDistance(float duration, float magnitude,
                                                                float distance, CVector3f pos) {
  CCameraShakeDataMP1 data = HardHorizShake(duration, magnitude);
  data.SetAttenuation(distance, pos);
  return data;
}

CCameraShakeDataMP1 CCameraShakeDataMP1::HardVertShakeDistance(float duration, float magnitude,
                                                               float distance, CVector3f pos) {
  CCameraShakeDataMP1 data = HardVertShake(duration, magnitude);
  data.SetAttenuation(distance, pos);
  return data;
}

CCameraShakeDataMP1 CCameraShakeDataMP1::VerticalOverrideShake(float duration) {
  return CCameraShakeDataMP1(kF_UseOverride | kF_UseRotation, duration, CVector3f::skZeroVector, 100.f,
                             CCameraShakeAxisData::NoMotion(), CCameraShakeAxisData::NoMotion(),
                             CCameraShakeAxisData::NoMotion(), kOT_Vertical, kROD_Forward, -1.f, -1.f,
                             0.6f, -1.f, -1.f, 20.f, 1.f, 2.f);
}

CCameraShakeEnvelope::CCameraShakeEnvelope(uint flags, float attackTime, float sustainTime,
                                           float duration, float magnitude)
: mFlags(flags)
, mValue(0.f)
, mMagnitude(magnitude)
, mAttackTime(attackTime)
, mSustainTime(sustainTime)
, mDuration(duration) {}

CCameraShakeEnvelope CCameraShakeEnvelope::NoMotion() {
  return CCameraShakeEnvelope(0, 0.f, 0.f, 0.f, 0.f);
}

void CCameraShakeEnvelope::Update(float curTime) {
  const float offTime = mAttackTime + mSustainTime;
  float factor = 1.f;
  if (curTime < mAttackTime && mAttackTime > 0.f) {
    factor = CMath::Clamp(0.f, curTime / mAttackTime, 1.f);
  }
  if (curTime >= offTime && mDuration > 0.f) {
    factor = 1.f - CMath::Clamp(0.f, (curTime - offTime) / mDuration, 1.f);
  }
  mValue = factor * mMagnitude;
}

float CCameraShakeEnvelope::GetValue() const { return mFlags & 1 ? mMagnitude : mValue; }

CCameraShakeAxisData::CCameraShakeAxisData(uint flags, const CCameraShakeEnvelope& am,
                                           const CCameraShakeEnvelope& fm)
: mUseModulation(flags), mAM(am), mFM(fm), mValue(0.f) {}

void CCameraShakeAxisData::UpdateMotion(float curTime, float duration, float distAtt) {
  if (__builtin_fabsf(duration) < 1e-5f || !IsModulated()) {
    mValue = 0.f;
    return;
  }
  mFM.Update(curTime);
  const float freq = mFM.GetValue() + 1.f;
  mAM.Update(curTime);
  mValue = sinf((duration - curTime) * (2.f * kPi) * freq) * mAM.GetValue() * distAtt;
}

CCameraShakeDataMP1::CCameraShakeDataMP1(
    uint flags, float duration, const CVector3f& sfxPos, float sfxDist,
    const CCameraShakeAxisData& shakerX, const CCameraShakeAxisData& shakerY,
    const CCameraShakeAxisData& shakerZ, ECameraShakerOverrideType overrideType,
    ECameraShakerRotationOverrideDirection rotationDirection, float overrideDuration,
    float overrideDistance, float overrideMagnitude, float oscillationMagnitude,
    float oscillationPeriod, float x100, float x104, float x108)
: mDuration(duration)
, mCurTime(0.f)
, mShakerX(shakerX)
, mShakerY(shakerY)
, mShakerZ(shakerZ)
, mShakerId(0)
, mFlags(flags)
, mSfxPos(sfxPos)
, mSfxDist(sfxDist)
, mDistanceScale(1.f)
, mOverrideType(overrideType)
, mRotationDirection(rotationDirection)
, mOverrideDuration(overrideDuration)
, mOverrideDistance(overrideDistance)
, mOverrideMagnitude(overrideMagnitude)
, mOscillationMagnitude(oscillationMagnitude)
, mOscillationPeriod(oscillationPeriod)
, x100_(x100)
, x104_(x104)
, x108_(x108) {}

CCameraShakeDataMP1::~CCameraShakeDataMP1() {
  mSfx.Stop();
  mSfx.SetNull();
}

CCameraShakeDataMP1 CCameraShakeDataMP1::CreateFromData(
    const CCameraShakeAxisData& shakerX, const CCameraShakeAxisData& shakerY,
    const CCameraShakeAxisData& shakerZ, float duration, bool useDistance, float sfxDist,
    float overrideDuration, float overrideDistance, bool useOverride,
    ECameraShakerOverrideType overrideType, float overrideMagnitude, float oscillationMagnitude,
    float oscillationPeriod, bool useRotation, float x100, float x104, float x108,
    ECameraShakerRotationOverrideDirection rotationDirection) {
  const bool rotation = x100 > 0.f && useRotation &&
                        ((x104 >= 0.f && x108 >= x104) || (x104 < 0.f && x108 < 0.f));
  uint flags = 0;
  if (useDistance) {
    flags |= kF_UseDistance;
  }
  if (overrideDistance >= 0.f) {
    flags |= kF_UseOverrideDistance;
  }
  if (useOverride) {
    flags |= kF_UseOverride;
  }
  if (rotation) {
    flags |= kF_UseRotation;
  }
  return CCameraShakeDataMP1(flags, duration, CVector3f::skZeroVector, sfxDist, shakerX, shakerY, shakerZ,
                             overrideType, rotationDirection, overrideDuration, overrideDistance,
                             useOverride ? overrideMagnitude : -1.f,
                             useOverride ? oscillationMagnitude : -1.f,
                             useOverride ? oscillationPeriod : -1.f, rotation ? x100 : -1.f,
                             rotation ? x104 : -1.f, rotation ? x108 : -1.f);
}

void CCameraShakeDataMP1::Update(float dt, CStateManager& mgr) {
  mCurTime += dt;
  float distAtt = 1.f;
  if (mFlags & (kF_UseDistance | kF_UseOverrideDistance)) {
    const CStateManagerGameLogicMP1& logic =
        *static_cast< const CStateManagerGameLogicMP1* >(mgr.GameLogic());
    const CActorMP1* from;
    if ((mFlags & kF_UseOverrideDistance) && logic.GetCameraManager()->IsInCinematicCamera()) {
      from = &logic.GetCameraManager()->GetCurrentCamera(mgr);
    } else {
      from = logic.GetPlayer();
    }
    const float distance = (mSfxPos - from->GetTransform().GetTranslation()).Magnitude();
    distAtt = 1.f - CMath::Clamp(0.f,
                                 distance / (mOverrideDistance > 0.f ? mOverrideDistance : mSfxDist),
                                 1.f);
    mDistanceScale = 1.f - CMath::FastCosR(distAtt * (kPi / 2.f));
  }
  mShakerX.UpdateMotion(mCurTime, GetDuration(), distAtt);
  mShakerY.UpdateMotion(mCurTime, GetDuration(), distAtt);
  mShakerZ.UpdateMotion(mCurTime, GetDuration(), distAtt);
}

float CCameraShakeDataMP1::GetDuration() const {
  return mOverrideDuration > 0.f ? mOverrideDuration : mDuration;
}

CVector3f CCameraShakeDataMP1::GeneratePoint() const {
  if (!(mFlags & kF_UseOverride)) {
    return CVector3f(-mShakerX.GetValue(), mShakerZ.GetValue(), mShakerY.GetValue());
  }
  CVector3f point = CVector3f::skZeroVector;
  switch (mOverrideType) {
  case kOT_Vertical:
    point.SetY(GetAttenuatedMagnitude());
    break;
  case kOT_Horizontal:
    point.SetX(-GetAttenuatedMagnitude());
    break;
  case kOT_Forward:
    point.SetZ(GetAttenuatedMagnitude());
    break;
  default:
    break;
  }
  return point;
}

float CCameraShakeDataMP1::GetAttenuatedMagnitude() const {
  float magnitude = CMath::FastMax(CMath::FastMax(mShakerX.GetMagnitude(), mShakerY.GetMagnitude()),
                                   mShakerZ.GetMagnitude());
  if (mOverrideMagnitude >= 0.f) {
    magnitude = mOverrideMagnitude;
  }
  float oscillation = 0.f;
  if (mOscillationMagnitude > 0.f && mOscillationPeriod > 0.f) {
    oscillation = CMath::FastMin(magnitude, mOscillationMagnitude) *
                  (CMath::FastSinR(mCurTime / mOscillationPeriod * (2.f * kPi) - kPi / 2.f) * 0.5f +
                   0.5f);
  }
  const float duration = GetDuration();
  const float fade =
      CMath::FastSinR((1.f - CMath::Clamp(0.f, mCurTime, duration) / duration) * (kPi / 2.f));
  return (magnitude - oscillation) * fade * mDistanceScale;
}

bool CCameraShakeDataMP1::IsSingleDirection() const {
  int count = 0;
  if (mShakerX.GetMagnitude() > 0.f) {
    ++count;
  }
  if (mShakerY.GetMagnitude() > 0.f) {
    ++count;
  }
  if (mShakerZ.GetMagnitude() > 0.f) {
    ++count;
  }
  return mOverrideType == kOT_Vertical || mOverrideType == kOT_Horizontal ||
         mOverrideType == kOT_Forward || count < 2;
}

CCameraShakeDataMP1 CCameraShakeDataMP1::UseOldCameraShakeScriptData(CInputStream& in) {
  const float xMag = in.Get< float >();
  in.Get< float >();
  in.Get< float >();
  in.Get< float >();
  const float zMag = in.Get< float >();
  in.Get< float >();
  const float duration = in.Get< float >();

  const CCameraShakeEnvelope xAM(0, 0.f, 0.f, duration, 2.f * xMag);
  const CCameraShakeEnvelope zAM(0, 0.f, 0.f, duration, 2.f * zMag);
  const CCameraShakeEnvelope xFM(0, 0.f, 0.f, 0.5f * duration, 3.f);
  const CCameraShakeEnvelope zFM(0, 0.f, 0.f, 0.5f * duration, 3.f);
  return CreateNoOverrideShakeData(0, duration, CVector3f::skZeroVector, 100.f,
                                   CCameraShakeAxisData(1, xAM, xFM),
                                   CCameraShakeAxisData::NoMotion(),
                                   CCameraShakeAxisData(1, zAM, zFM));
}

CCameraShakeDataMP1 CCameraShakeDataMP1::EatOldCameraShakerData(CInputStream& in) {
  in.Get< int >();
  in.Get< float >();
  in.Get< float >();
  in.Get< float >();
  in.Get< float >();
  in.Get< float >();
  in.Get< float >();
  in.Get< float >();
  in.ReadBool();
  return SoftHorizShake(0.5f, 0.75f);
}

float CCameraShakeDataMP1::GetMaxAmplitude() const {
  float result = 0.f;
  if (mShakerX.IsModulated()) {
    result = mShakerX.GetAmplitude();
  }
  if (mShakerY.IsModulated() && mShakerY.GetAmplitude() > result) {
    result = mShakerY.GetAmplitude();
  }
  if (mShakerZ.IsModulated() && mShakerZ.GetAmplitude() > result) {
    result = mShakerZ.GetAmplitude();
  }
  return result;
}

float CCameraShakeDataMP1::GetMaxSeverity() const {
  float result = 0.f;
  if (mShakerX.IsModulated()) {
    result = mShakerX.GetSeverity();
  }
  if (mShakerY.IsModulated() && mShakerY.GetSeverity() > result) {
    result = mShakerY.GetSeverity();
  }
  if (mShakerZ.IsModulated() && mShakerZ.GetSeverity() > result) {
    result = mShakerZ.GetSeverity();
  }
  return result;
}

void CCameraShakeDataMP1::ResetTime() { mCurTime = 0.f; }

void CCameraShakeDataMP1::SetTranslation(const CVector3f& pos) {
  mSfxPos = pos;
  if (mSfx.IsPlaying() && (mFlags & kF_UseDistance)) {
    mSfx.SetTransform(CTransform4f::Translate(pos));
  }
}

bool CCameraShakeDataMP1::Finished() const { return mCurTime >= GetDuration(); }

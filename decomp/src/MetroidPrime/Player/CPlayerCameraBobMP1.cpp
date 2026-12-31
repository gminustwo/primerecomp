#include "MetroidPrime/Player/CPlayerCameraBobMP1.hpp"

#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_CameraBob_MP1Typedef.hpp"
#include "libm.h"
#include "rstl/algorithm.hpp"

float CPlayerCameraBobMP1::kCameraBobExtentX = 0.071f;
float CPlayerCameraBobMP1::kCameraBobExtentY = 0.142f;
float CPlayerCameraBobMP1::kCameraBobPeriod = 0.47f;
float CPlayerCameraBobMP1::kOrbitBobScale = 0.77f;
float CPlayerCameraBobMP1::kMaxOrbitBobScale = 0.8f;
float CPlayerCameraBobMP1::kSlowSpeedPeriodScale = 0.3f;
float CPlayerCameraBobMP1::kTargetMagnitudeTrackingRate = 0.1f;
float CPlayerCameraBobMP1::kLandingBobSpringConstant = 150.f;
float CPlayerCameraBobMP1::kPeakNegativeVerticalSpeedForHeavyLanding = -30.f;
float CPlayerCameraBobMP1::kMaxNegativeVerticalSpeedConsidered = -35.f;
float CPlayerCameraBobMP1::kHeavyLandingBobSpringConstant = 40.f;
float CPlayerCameraBobMP1::kHeavyLandingHelmetBobSpringConstant = 80.f;
float CPlayerCameraBobMP1::kViewWanderRadius = 0.03f;
float CPlayerCameraBobMP1::kViewWanderSpeedMin = 0.1f;
float CPlayerCameraBobMP1::kViewWanderSpeedMax = 0.3f;
float CPlayerCameraBobMP1::kViewWanderRollVariation = 0.3f;
float CPlayerCameraBobMP1::kGunBobMagnitude = 0.3f;
float CPlayerCameraBobMP1::kHelmetBobMagnitude = 2.f;
float CPlayerCameraBobMP1::kHeavyLandingViewDip = 2.f;
float CPlayerCameraBobMP1::kLandingBobDamping = CMath::SqrtF(kLandingBobSpringConstant) * 2.f;
float CPlayerCameraBobMP1::kHeavyLandingBobDamping =
    CMath::SqrtF(kHeavyLandingBobSpringConstant) * 4.f;
float CPlayerCameraBobMP1::kHeavyLandingHelmetBobDamping =
    CMath::SqrtF(kHeavyLandingHelmetBobSpringConstant) * 6.f;

CPlayerCameraBobMP1::CPlayerCameraBobMP1(ECameraBobType type, const CVector2f& extent,
                                         float bobPeriod)
: mType(type)
, mExtent(extent)
, mBobPeriod(bobPeriod)
, mTargetBobMagnitude(0.f)
, mBobMagnitude(0.f)
, mBobTimeScale(0.f)
, mBobTime(0.f)
, mOldState(kCBS_Unspecified)
, mCurState(kCBS_Unspecified)
, mApplyLandingTrans(false)
, mHardLand(false)
, mCameraBobTransform(CTransform4f::skIdentity)
, mPlayerVelocity(0.f, 0.f, 0.f)
, mPlayerPeakFallVel(0.f)
, mLandingVelocity(0.f)
, mLandingTranslation(0.f)
, mLastLandingTranslation(0.f)
, mCamVelocity(0.f)
, mCamTranslation(0.f)
, mWanderTime(0.f)
, mViewWanderSpeed(kViewWanderSpeedMin)
, mWanderIndex(0)
, mViewWanderXf(CTransform4f::skIdentity)
, mWanderMagnitude(1.1920929e-7f)
, mTargetWanderMagnitude(0.f) {
  for (int i = 0; i < 4; ++i) {
    mWanderPoints.push_back(CVector3f::skForwardVector);
  }
  for (int i = 0; i < 4; ++i) {
    mWanderPitches.push_back(0.f);
  }
}

void CPlayerCameraBobMP1::ReadTweaks(CInputStream& in) {
  kCameraBobExtentX = in.Get< float >();
  kCameraBobExtentY = in.Get< float >();
  kCameraBobPeriod = in.Get< float >();
  kOrbitBobScale = in.Get< float >();
  kMaxOrbitBobScale = in.Get< float >();
  kSlowSpeedPeriodScale = in.Get< float >();
  kTargetMagnitudeTrackingRate = in.Get< float >();
  kLandingBobSpringConstant = in.Get< float >();
  kViewWanderRadius = in.Get< float >();
  kViewWanderSpeedMin = in.Get< float >();
  kViewWanderSpeedMax = in.Get< float >();
  kViewWanderRollVariation = in.Get< float >();
  kGunBobMagnitude = in.Get< float >();
  kHelmetBobMagnitude = in.Get< float >();

  // The view sways less than on the GameCube, whatever the file says.
  kCameraBobExtentX = 0.04f;
  kCameraBobExtentY = 0.06f;
}

void CPlayerCameraBobMP1::ReadTweaks(const SLdrTwk_CameraBob_MP1Typedef& from) {
  kCameraBobPeriod = from.mCameraBobPeriod;
  kOrbitBobScale = from.mOrbitBobScale;
  kMaxOrbitBobScale = from.mMaxOrbitBobScale;
  kSlowSpeedPeriodScale = from.mSlowSpeedPeriodScale;
  kTargetMagnitudeTrackingRate = from.mTargetMagnitudeTrackingRate;
  kLandingBobSpringConstant = from.mLandingBobSpringConstant;
  kViewWanderRadius = from.mViewWanderRadius;
  kViewWanderSpeedMin = from.mViewWanderSpeedMin;
  kViewWanderSpeedMax = from.mViewWanderSpeedMax;
  kViewWanderRollVariation = from.mViewWanderRollVariation;
  kGunBobMagnitude = from.mGunBobMagnitude;
  kHelmetBobMagnitude = from.mHelmetBobMagnitude;

  kCameraBobExtentX = 0.04f;
  kCameraBobExtentY = 0.06f;
}

// A step toward the target, or the target itself when it's near.
static inline float Track(float value, float target, float rate) {
  const float next = value + (target - value) * rate;
  return __builtin_fabsf(value - target) < 0.00001f ? target : next;
}

void CPlayerCameraBobMP1::Update(float dt, CStateManager& mgr, CEntityMP1& entity) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (logic.GetGameState() == CStateManagerGameLogicMP1::kGS_SoftPaused ||
      logic.GetPlayer()->GetFrozenState()) {
    return;
  }

  mBobTime += mBobTimeScale * dt;
  mLastLandingTranslation = mLandingTranslation;
  if (mApplyLandingTrans) {
    const float damping = mHardLand ? kHeavyLandingBobDamping : kLandingBobDamping;
    const float spring = mHardLand ? kHeavyLandingBobSpringConstant : kLandingBobSpringConstant;
    mLandingVelocity += (mLandingVelocity * -damping - spring * mLandingTranslation) * dt;
    mLandingTranslation += mLandingVelocity * dt;
    mCamVelocity += (mCamVelocity * -kHeavyLandingHelmetBobDamping -
                     kHeavyLandingHelmetBobSpringConstant * mCamTranslation) *
                    dt;
    mCamTranslation += mCamVelocity * dt;
    if (__builtin_fabsf(mLandingVelocity) < 0.005f &&
        __builtin_fabsf(mLandingTranslation) < 0.005f && __builtin_fabsf(mCamVelocity) < 0.005f &&
        __builtin_fabsf(mCamTranslation) < 0.005f) {
      mApplyLandingTrans = false;
      mLandingTranslation = 0.f;
      mCamTranslation = 0.f;
    }
  }

  mTargetWanderMagnitude = mCurState == kCBS_WalkNoBob ? 1.f : 0.f;
  const float factor = logic.GetCameraManager()->GetFirstPersonPitchFactor();
  mLandingTranslation *= factor;
  mCamTranslation *= factor;
  mTargetWanderMagnitude *= factor;
  if (logic.GetPlayer()->GetDoneSidewaysDashing()) {
    mLandingTranslation *= 0.f;
    mCamTranslation *= 0.f;
    mTargetWanderMagnitude *= 0.f;
  }
  if (logic.GetCameraManager()->IsInCinematicCamera()) {
    mTargetWanderMagnitude = 0.f;
  }

  mWanderMagnitude = CMath::NeonMax(
      Track(mWanderMagnitude, mTargetWanderMagnitude, kTargetMagnitudeTrackingRate), 0.f);
  mBobMagnitude = Track(mBobMagnitude, mTargetBobMagnitude, kTargetMagnitudeTrackingRate);
  UpdateViewWander(dt, mgr, entity);
  mCameraBobTransform =
      CalculateCameraBobTransformation() * GetViewWanderTransform() *
      CTransform4f::LookAt(CVector3f::skZeroVector,
                           CVector3f(-0.f, mCamTranslation, kHeavyLandingViewDip),
                           CVector3f::skUpVector, 1.9073486e-06f);
}

void CPlayerCameraBobMP1::UpdateViewWander(float dt, CStateManager& mgr, CEntityMP1& entity) {
  const CVector3f point = CMath::GetCatmullRomSplinePoint(
      mWanderPoints[mWanderIndex], mWanderPoints[(mWanderIndex + 1) % 4],
      mWanderPoints[(mWanderIndex + 2) % 4], mWanderPoints[(mWanderIndex + 3) % 4], mWanderTime);
  const float pitch = CMath::GetCatmullRomSplinePoint(
      mWanderPitches[mWanderIndex], mWanderPitches[(mWanderIndex + 1) % 4],
      mWanderPitches[(mWanderIndex + 2) % 4], mWanderPitches[(mWanderIndex + 3) % 4], mWanderTime);
  const CVector3f target(point.GetX() * mWanderMagnitude, mWanderMagnitude * point.GetY(),
                         point.GetZ());
  mViewWanderXf = CTransform4f::LookAt(CVector3f(0.f, 0.f, 0.f), target, CVector3f::skUpVector,
                                       1.9073486e-06f) *
                  CTransform4f::RotateZ(CRelAngle::FromRadians(pitch * mWanderMagnitude));

  mWanderTime += mViewWanderSpeed * dt;
  if (mWanderTime >= 1.f) {
    CRandom16& random = entity.Area()->Random();
    mWanderPoints[mWanderIndex] = CalculateRandomViewWanderPosition(mgr, entity);
    mWanderPitches[mWanderIndex] = CalculateRandomViewWanderPitch(mgr, entity);
    mViewWanderSpeed =
        kViewWanderSpeedMin + random.Float() * (kViewWanderSpeedMax - kViewWanderSpeedMin);
    mWanderIndex = (mWanderIndex + 1) % 4;
    mWanderTime -= 1.f;
  }
}

CTransform4f CPlayerCameraBobMP1::CalculateCameraBobTransformation() const {
  float x = 0.f;
  float y = 0.f;
  CalculateMovingTranslation(x, y);
  if (mApplyLandingTrans) {
    y = CalculateLandingTranslation() + y;
  }
  return CTransform4f::Translate(CVector3f(-x, y, 0.f));
}

const CTransform4f& CPlayerCameraBobMP1::GetViewWanderTransform() const { return mViewWanderXf; }

void CPlayerCameraBobMP1::SetBobTimeScale(float scale) {
  mBobTimeScale = __builtin_fminf(__builtin_fmaxf(scale, 0.f), 1.f);
}

void CPlayerCameraBobMP1::SetBobMagnitude(float magnitude) {
  mTargetBobMagnitude = __builtin_fminf(__builtin_fmaxf(magnitude, 0.f), 1.f);
}

void CPlayerCameraBobMP1::CalculateMovingTranslation(float& x, float& y) const {
  switch (mType) {
  case kCBT_Zero: {
    const float angle = fmodf(mBobTime, mBobPeriod * 2.f) * (CMath::skPi * 2.f) / mBobPeriod;
    x = mExtent.GetX() * mBobMagnitude * sinf(angle);
    const float height = mExtent.GetY() * mBobMagnitude;
    const float cosine = cosf(angle * 0.5f);
    y = height * cosine * __builtin_fabsf(cosf(angle * 0.5f));
    break;
  }
  case kCBT_One: {
    const float time = fmodf(mBobTime, mBobPeriod * 2.f);
    const float angle = time * CMath::skPi / mBobPeriod;
    x = mExtent.GetX() * mBobMagnitude *
        (time > mBobPeriod ? 2.f - time / mBobPeriod : time / mBobPeriod);
    const float sine = sinf(fmodf(angle, CMath::skPi));
    y = (1.f - sine) * (mExtent.GetY() * mBobMagnitude) * 0.5f +
        (1.f - sine * sine) * (mExtent.GetY() * mBobMagnitude) * 0.5f;
    break;
  }
  }
}

float CPlayerCameraBobMP1::CalculateLandingTranslation() const { return mLandingTranslation; }

CTransform4f CPlayerCameraBobMP1::GetCameraBobTransformation() const { return mCameraBobTransform; }

CTransform4f CPlayerCameraBobMP1::GetGunBobTransformation(const CStateManager&) const {
  return CTransform4f::Translate(GetCameraBobTranslation() * (kGunBobMagnitude + 1.f));
}

CVector3f CPlayerCameraBobMP1::GetHelmetBobTranslation() const {
  return (GetCameraBobTranslation() - CVector3f(-0.f, mCamTranslation, 0.f)) * kHelmetBobMagnitude;
}

void CPlayerCameraBobMP1::ResetBobStartTime() { mBobTime = 0.f; }

void CPlayerCameraBobMP1::SetState(ECameraBobState state, CStateManager& mgr, CEntityMP1& entity) {
  if (mCurState == state) {
    return;
  }

  mOldState = mCurState;
  mCurState = state;
  if (mOldState == kCBS_InAir && !GameLogicMP1(mgr).GetPlayer()->GetFrozenState()) {
    mApplyLandingTrans = true;
    mPlayerPeakFallVel = kMaxNegativeVerticalSpeedConsidered < mPlayerPeakFallVel
                             ? mPlayerPeakFallVel
                             : kMaxNegativeVerticalSpeedConsidered;
    mHardLand = mPlayerPeakFallVel < kPeakNegativeVerticalSpeedForHeavyLanding;
    if (mHardLand) {
      mCamVelocity += mPlayerPeakFallVel;
    }
    mLandingVelocity += mPlayerPeakFallVel;
    mPlayerPeakFallVel = 0.f;
  }

  if (mCurState == kCBS_WalkNoBob) {
    InitViewWander(mgr, entity);
  }
}

void CPlayerCameraBobMP1::InitViewWander(CStateManager& mgr, CEntityMP1& entity) {
  mWanderPoints[0] = CVector3f::skForwardVector;
  mWanderPoints[1] = mWanderPoints[0];
  mWanderPoints[2] = mWanderPoints[0];
  mWanderPoints[3] = CalculateRandomViewWanderPosition(mgr, entity);
  mWanderPitches[0] = 0.f;
  mWanderPitches[1] = mWanderPitches[0];
  mWanderPitches[2] = mWanderPitches[0];
  mWanderPitches[3] = CalculateRandomViewWanderPitch(mgr, entity);
  CRandom16& random = entity.Area()->Random();
  mViewWanderSpeed =
      kViewWanderSpeedMin + random.Float() * (kViewWanderSpeedMax - kViewWanderSpeedMin);
  mWanderTime = 0.f;
  mWanderIndex = 0;
}

void CPlayerCameraBobMP1::SetPlayerVelocity(const CVector3f& velocity) {
  mPlayerVelocity = velocity;
  mPlayerPeakFallVel =
      velocity.GetY() < mPlayerPeakFallVel ? velocity.GetY() : mPlayerPeakFallVel;
}

CVector3f CPlayerCameraBobMP1::CalculateRandomViewWanderPosition(CStateManager&,
                                                                 CEntityMP1& entity) {
  CRandom16& random = entity.Area()->Random();
  const float angle = random.Float() * CMath::skPi * 2.f;
  const float radius = random.Float() * kViewWanderRadius;
  const float x = -sinf(angle);
  const float y = cosf(angle);
  return CVector3f(radius * x, radius * y, 1.f);
}

float CPlayerCameraBobMP1::CalculateRandomViewWanderPitch(CStateManager&, CEntityMP1& entity) {
  return CRelAngle::FromDegrees(kViewWanderRollVariation *
                                ((entity.Area()->Random().Float() - 0.5f) * 2.f))
      .AsRadians();
}

#include "MetroidPrime/Cameras/NCameraInterpolation.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "MetroidPrime/Components/CCameraHintGOC.hpp"
#include "MetroidPrime/Components/CCustomInterpolationGOC.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraInterpolation.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"

#include "libm.h"

namespace NCameraInterpolation {

static const float skEpsilon = 0.00001f; // the names in here are guesses

static inline bool IsNearZero(float v) { return __builtin_fabsf(v) < skEpsilon; }

static inline float ClampToOne(float v) { return CMath::Clamp(0.f, v, 1.f); }

SInterpolationMethodData::SInterpolationMethodData(EControlType type, const CMayaSpline& spline,
                                                   float duration, float easeIn, float easeOut)
: mType(type)
, mSpline(spline)
, mDuration(duration)
, mEaseIn(easeIn)
, mEaseOut(easeOut)
, mTimer(0.f) {
  if (mType == kCT_Spline) {
    mDuration = spline.GetMaxTime();
  }
}

SInterpolationMethodData
SInterpolationMethodData::FromScriptData(const SLdrInterpolationMethod& data) {
  return SInterpolationMethodData(EControlType(data.mInterpolationControlType), data.mSpline,
                                  data.mDuration, data.mEaseIn, data.mEaseOut);
}

void SInterpolationMethodData::IncrementTimer(const CStateManager& mgr, float dt,
                                              const CGameCamera& camera) {
  if (mType == kCT_TargetSpeed) {
    if (const ICameraTargetGOC* target = camera.GetWatchedObject(mgr)) {
      const CVector3f& motion = 
          target->GetTargetMotion().GetDisplacement(NCameraTarget::kIPM_Yes);
      mTimer += CVector2f(motion.GetX(), motion.GetZ()).Magnitude();
    }
    return;
  }
  mTimer += dt;
}

float SInterpolationMethodData::CalculateInterpolationFactor() const {
  float t = 0.f;
  if (!IsNearZero(mDuration)) {
    t = ClampToOne(mTimer * FastReciprocalF(mDuration));
  }
  if (IsNearZero(t)) {
    return 0.f;
  }
  switch (mType) {
  case kCT_Linear:
  case kCT_TargetSpeed:
    return t;
  case kCT_Sine:
    return ClampToOne(sinf(t * 90.f * (CMath::skPi / 180.f)));
  case kCT_Cosine:
    return ClampToOne((sinf(t * CMath::skPi + 1.5f * CMath::skPi) + 1.f) * 0.5f);
  case kCT_EaseInOut:
    return ClampToOne(CMath::EaseInOut(t, CMath::kET_Sine, mEaseIn, mEaseOut, 0.f, 1.f, 2.f));
  case kCT_Spline:
    return ClampToOne(mSpline.EvaluateAt(mTimer, nullptr));
  case kCT_Unknown6:
    return ClampToOne(t);
  default:
    return ClampToOne(CMath::EaseInOut(t, CMath::kET_Sine, 0.4f, 0.6f, 0.f, 1.f, 2.f));
  }
}

SMotionInterpolationData::SMotionInterpolationData(EMotionType type,
                                                   CMotionSpline::ESplineType splineType,
                                                   const SInterpolationMethodData& method,
                                                   const rstl::ncrc_ptr< CConvergence >& convergence)
: mType(type), mSplineType(splineType), mMethod(method), mConvergence(convergence) {}

bool SMotionInterpolationData::ReachedDuration() const {
  if (mType == kMT_None) {
    return true;
  }
  if (mType == kMT_Convergence) {
    return IsNearZero(mConvergence->GetValue() - mConvergence->GetTarget());
  }
  return mMethod.mType == kCT_None || mMethod.mDuration <= mMethod.mTimer;
}

SOrientationInterpolationData::SOrientationInterpolationData(
    EOrientationType type, const SInterpolationMethodData& method,
    const rstl::ncrc_ptr< CConvergence >& convergence)
: mType(type), mMethod(method), mConvergence(convergence) {}

bool SOrientationInterpolationData::ReachedDuration() const {
  if (mType == kOT_ConvergeAngle || mType == kOT_ConvergeLookAt) {
    return IsNearZero(mConvergence->GetValue() - mConvergence->GetTarget());
  }
  return mType == kOT_None || mMethod.mType == kCT_None || mMethod.mDuration <= mMethod.mTimer;
}

SInterpolationData::SInterpolationData(const SMotionInterpolationData& motion,
                                       const SOrientationInterpolationData& orientation,
                                       const SFOVInterpolationData& fov, uint flags,
                                       float endDistance, float endAngle, const TBehaviorDataList& behaviors)
: mFlags(flags)
, mEndDistance(endDistance)
, mEndAngle(endAngle)
, mMotion(motion)
, mOrientation(orientation)
, mFov(fov)
, mBehaviors(behaviors) {}

SInterpolationData SInterpolationData::CreateStandardInterpolation() {
  const CMayaSpline spline = CMayaSpline::BuildLinearSpline(0.f, 0.f, 2.f, 1.f);
  const SMotionInterpolationData motion(
      kMT_RampUp, CMotionSpline::ESplineType(2),
      SInterpolationMethodData(kCT_Linear, spline, 2.f, 0.25f, 0.75f),
      rstl::ncrc_ptr< CConvergence >());
  const SOrientationInterpolationData orientation(
      kOT_Angle, SInterpolationMethodData(kCT_Linear, spline, 2.f, 0.25f, 0.75f),
      rstl::ncrc_ptr< CConvergence >());
  const SFOVInterpolationData fov(kFT_Interpolate,
                                  SInterpolationMethodData(kCT_Linear, spline, 2.f, 0.25f, 0.75f));
  return SInterpolationData(motion, orientation, fov, kIF_TeleportFilter | kIF_EndOnCollision, 0.f, 0.f,
                            TBehaviorDataList());
}

SInterpolationData SInterpolationData::CreateNoInterpolation() {
  const SInterpolationMethodData method(kCT_None, CMayaSpline(), 0.f, 0.f, 0.f);
  return SInterpolationData(
      SMotionInterpolationData(kMT_None, CMotionSpline::ESplineType(2), method,
                               rstl::ncrc_ptr< CConvergence >()),
      SOrientationInterpolationData(kOT_None, method, rstl::ncrc_ptr< CConvergence >()),
      SFOVInterpolationData(kFT_None, method), kIF_None, 0.f, 0.f, TBehaviorDataList());
}

SInterpolationData SInterpolationData::CreateResetSelfInterpolation() {
  const CMayaSpline spline = CMayaSpline::BuildLinearSpline(0.f, 0.f, 2.f, 1.f);
  const SMotionInterpolationData motion(
      kMT_RampUp, CMotionSpline::ESplineType(2),
      SInterpolationMethodData(kCT_EaseInOut, spline, 2.f, 0.25f, 0.75f),
      rstl::ncrc_ptr< CConvergence >());
  const SOrientationInterpolationData orientation(
      kOT_CurrentAngle, SInterpolationMethodData(kCT_EaseInOut, spline, 2.f, 0.25f, 0.75f),
      rstl::ncrc_ptr< CConvergence >());
  const SFOVInterpolationData fov(kFT_Interpolate,
                                  SInterpolationMethodData(kCT_EaseInOut, spline, 2.f, 0.25f, 0.75f));
  return SInterpolationData(motion, orientation, fov, kIF_TeleportFilter | kIF_EndOnCollision, 0.f, 0.f,
                            TBehaviorDataList());
}

SInterpolationData SInterpolationData::FromScriptData(const SLdrCameraInterpolation& data) {
  if (!data.mEnabled) {
    return CreateNoInterpolation();
  }

  const SLdrMotionInterpolationMethod& motionData = data.mMotionInterpolationMethod;
  rstl::ncrc_ptr< CConvergence > motionConvergence;
  if (EMotionType(motionData.mInterpolationMotionType) == kMT_Convergence) {
    motionConvergence = rstl::ncrc_ptr< CConvergence >(LdrToConvergence(motionData.mConvergence));
  }
  const SMotionInterpolationData motion(
      EMotionType(motionData.mInterpolationMotionType),
      CMotionSpline::ESplineType(motionData.mSplineType),
      SInterpolationMethodData::FromScriptData(motionData.mInterpolationMethod), motionConvergence);

  const SLdrOrientationInterpolationMethod& orientationData = data.mOrientationInterpolationMethod;
  const EOrientationType orientationType =
      EOrientationType(orientationData.mInterpolationOrientationType);
  rstl::ncrc_ptr< CConvergence > orientationConvergence;
  if (orientationType == kOT_ConvergeAngle || orientationType == kOT_ConvergeLookAt) {
    orientationConvergence =
        rstl::ncrc_ptr< CConvergence >(LdrToConvergence(orientationData.mConvergence));
  }
  const SOrientationInterpolationData orientation(
      orientationType,
      SInterpolationMethodData::FromScriptData(orientationData.mInterpolationMethod),
      orientationConvergence);

  const SLdrFOVInterpolationMethod& fovData = data.mFOVInterpolationMethod;
  const SFOVInterpolationData fov(
      EFOVType(fovData.mInterpolationFOVType),
      SInterpolationMethodData::FromScriptData(fovData.mInterpolationMethod));

  const SLdrInterpolationOptions& options = data.mInterpolationOptions;
  const uint flags = uint(options.x8_) | uint(options.x9_) << 1 | uint(options.xa_) << 2 |
                     uint(options.xb_) << 3 | uint(options.xc_) << 4 | uint(options.xd_) << 5 |
                     uint(options.xe_) << 6 | uint(options.xf_) << 7;
  const TBehaviorDataList none;
  return SInterpolationData(motion, orientation, fov, flags, options.x0_, options.x4_,
                            data.mUseBehaviors ? data.mBehaviors : none);
}

SInterpolationData& SInterpolationData::operator=(const SInterpolationData& other) = default;

bool SInterpolationData::IsValid() const {
  return mMotion.mType != kMT_None || mFov.mType != kFT_None || mOrientation.mType != kOT_None;
}

TUniqueId check_for_custom_interpolation(const CStateManager& mgr, TUniqueId fromHint,
                                         TUniqueId toHint) {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  if (const CCameraHintGOC* hint =
          CCameraHintGOC::CastToConstPtr(objects.GetComponentById(fromHint))) {
    rstl::vector< TUniqueId > ids;
    hint->GetCustomInterpolations(mgr, ids);
    for (const TUniqueId& id : ids) {
      const CCustomInterpolationGOC* interpolation =
          CCustomInterpolationGOC::CastToConstPtr(objects.GetComponentById(id));
      if (interpolation != nullptr && interpolation->IsReallyActive() &&
          interpolation->IsLinkedToDestinationCameraHint(mgr, toHint)) {
        return id;
      }
    }
  }
  return kInvalidUniqueId;
}

bool is_interpolation_needed(const CGameCamera& from, const CGameCamera& to, uint flags) {
  if (&from == &to || (flags & kIF_Always) != 0) {
    return true;
  }
  const SCameraState& a = from.GetState();
  const SCameraState& b = to.GetState();
  if (!IsNearZero(a.mVerticalFov.AsRadians() - b.mVerticalFov.AsRadians())) {
    return true;
  }
  return !close_enough(a.mTransform, b.mTransform, 0.001f);
}

} // namespace NCameraInterpolation

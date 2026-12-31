#include "MetroidPrime/Cameras/Behaviors/CInterpolationCameraBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraState.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "MetroidPrime/Components/CCustomInterpolationGOC.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NBlendUtils.hpp"
#include "MetroidPrime/NGameSpline.hpp"

#include "libm.h"

using namespace NCameraInterpolation;

static const float skLookAtTolerance = 1.9073486e-6f; // the names in here are guesses
static const float skMinDistance = 0.01f;
static const float skMinAngle = 0.001f; // in degrees

static inline float AngleFromCos(float cosAngle) { return float(acos(double(CMath::Clamp(-1.f, cosAngle, 1.f)))); }

static inline float ZeroIfSmall(float v, float min) { return v > min ? v : 0.f; }

CInterpolationCameraBehavior::CInterpolationCameraBehavior(const CGameCamera& from,
                                                           const CGameCamera& to,
                                                           const SInterpolationData& data)
: CCameraBehavior(NCameraData::kCBT_Interpolation)
, mFromHintId(from.GetCameraHintId())
, mToCameraId(to.GetUniqueId())
, mMotion(data.mMotion)
, mOrientation(data.mOrientation)
, mFov(data.mFov)
, mVelocity((from.GetState().mTransform.GetTranslation() -
             from.GetPreviousState().mTransform.GetTranslation()) *
            FastReciprocalF(CGameArchitectureSupport::GetSimulationTimeStep()))
, mLookAtVelocity(from.GetState().mDesiredLookAtPosition.valid() &&
                          from.GetPreviousState().mDesiredLookAtPosition.valid()
                      ? (*from.GetState().mDesiredLookAtPosition -
                         *from.GetPreviousState().mDesiredLookAtPosition) *
                            FastReciprocalF(CGameArchitectureSupport::GetSimulationTimeStep())
                      : CVector3f::skZeroVector)
, mStartDistance(0.f)
, mStartAngle(CRelAngle::FromRadians(0.f))
, mStartFov(CAbsAngle::FromRadians(0.f))
, mMotionSpline(false, 1.f, CMotionSpline::kST_Bezier)
, mOrientationSpline(false, 1.f, CMotionSpline::kST_Bezier)
, x2f8_(0.f)
, mRotationPoint(CVector2f::skZeroVector)
, mAligned(false) {}

CInterpolationCameraBehavior::~CInterpolationCameraBehavior() {}

void CInterpolationCameraBehavior::Initialize(CStateManager& mgr, const CGameCamera& camera) {
  CGameCamera* to = CGameCamera::CastToPtr(mgr.ObjectManager().ComponentById(mToCameraId));
  if (to == nullptr) {
    return;
  }
  mStartDistance =
      (to->GetPlacement().mTranslation - camera.GetPlacement().mTranslation).Magnitude();
  mStartAngle = CRelAngle::FromRadians(
      AngleFromCos(CVector3f::Dot(to->GetPlacement().mTransform.GetColumn(2),
                                  camera.GetPlacement().mTransform.GetColumn(2))));
  mStartFov = camera.GetVerticalFOV();

  const CStateManagerObject& objects = mgr.GetObjectManager();
  const CCustomInterpolationGOC* custom = CCustomInterpolationGOC::CastToConstPtr(
      objects.GetComponentById(check_for_custom_interpolation(mgr, mFromHintId, to->GetCameraHintId())));

  switch (mMotion.mType) {
  case kMT_Spline:
  case kMT_Path: {
    const TUniqueId pathId = custom != nullptr ? custom->GetPositionPathControlId(mgr) : kInvalidUniqueId;
    const CPathControlGOC* path = CPathControlGOC::CastToConstPtr(objects.GetComponentById(pathId));
    if (mMotion.mType == kMT_Path) {
      if (path != nullptr) {
        SetupMotionSpline(path->GetSpline());
      }
    } else {
      SetupMotionInterpolationPath(camera, *to, path);
    }
    break;
  }
  case kMT_Rotation: {
    const CVector3f lookAt = camera.GetDesiredLookAtPosition();
    mRotationPoint = CVector2f(lookAt.GetX(), lookAt.GetZ());
    if (custom != nullptr) {
      const CEntityGOC* point =
          CEntityGOC::CastToConstPtr(objects.GetComponentById(custom->GetRotationPointId(mgr)));
      if (point != nullptr) {
        const CVector3f& position = point->Placement().mTranslation;
        mRotationPoint = CVector2f(position.GetX(), position.GetZ());
      }
    }
    break;
  }
  case kMT_Teleport:
    to->TeleportCamera(camera.GetState().mTransform);
    break;
  case kMT_Convergence:
    mMotion.mConvergence->SetValue(mStartDistance);
    mMotion.mConvergence->SetVelocity(-mVelocity.Magnitude());
    break;
  default:
    break;
  }

  switch (mOrientation.mType) {
  case kOT_Path:
    if (custom != nullptr) {
      const CPathControlGOC* path = CPathControlGOC::CastToConstPtr(
          objects.GetComponentById(custom->GetOrientationPathControlId(mgr)));
      if (path != nullptr) {
        SetupOrientationSpline(path->GetSpline());
      }
    }
    break;
  case kOT_ConvergeLookAt:
    if (to->GetState().mDesiredLookAtPosition.valid() &&
        camera.GetState().mDesiredLookAtPosition.valid()) {
      const CVector3f offset =
          *camera.GetState().mDesiredLookAtPosition - *to->GetState().mDesiredLookAtPosition;
      mOrientation.mConvergence->SetValue(offset.Magnitude());
      mOrientation.mConvergence->SetVelocity(-mLookAtVelocity.Magnitude());
      break;
    }
    mOrientation.mType = kOT_ConvergeAngle;
    [[fallthrough]];
  case kOT_ConvergeAngle:
    mOrientation.mConvergence->SetValue(mStartAngle.AsDegrees());
    break;
  default:
    break;
  }
}

void CInterpolationCameraBehavior::SetupMotionInterpolationPath(const CGameCamera& from,
                                                                const CGameCamera& to,
                                                                const CPathControlGOC* path) {
  CMotionSpline spline(false, mMotion.mMethod.mDuration,
                       path != nullptr ? path->GetSpline().GetType() : mMotion.mSplineType);
  const CVector3f end = to.GetPlacement().mTranslation;
  const CVector3f start = from.GetPlacement().mTranslation;
  spline.ClearKnotsAndControlPoints(5);
  spline.AddKnotAndControlPoint(start);
  if (path != nullptr) {
    const CMotionSpline& pathSpline = path->GetSpline();
    const float startLength = NGameSpline::find_closest_end(pathSpline, start);
    const float endLength = pathSpline.FindClosestLengthOnSpline(startLength, end);
    spline.AddKnotAndControlPoint(pathSpline.GetInterpolatedSplinePointByLength(startLength));
    spline.AddKnotAndControlPoint(
        pathSpline.GetInterpolatedSplinePointByLength((startLength + endLength) * 0.5f));
    spline.AddKnotAndControlPoint(pathSpline.GetInterpolatedSplinePointByLength(endLength));
  } else {
    const CVector3f flat(end.GetX() - start.GetX(), 0.f, end.GetZ() - start.GetZ());
    spline.AddKnotAndControlPoint(start + flat);
    CVector3f forward = to.GetPlacement().mTransform.GetColumn(2);
    forward.SetY(0.f);
    if (forward.IsNormalizable()) {
      forward.Normalize();
    }
    forward = forward * flat.Magnitude();
    spline.AddKnotAndControlPoint(end - forward);
    spline.AddKnotAndControlPoint(end);
  }
  spline.AddKnotAndControlPoint(end);
  SetupMotionSpline(spline);
}

void CInterpolationCameraBehavior::SetupMotionSpline(const CMotionSpline& spline) {
  mMotionSpline = spline;
  mMotionSpline.CalculateLength();
}

void CInterpolationCameraBehavior::SetupOrientationSpline(const CMotionSpline& spline) {
  mOrientationSpline = spline;
  mOrientationSpline.CalculateLength();
}

void CInterpolationCameraBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                          SCameraState& state) {
  const CGameCamera* to =
      CGameCamera::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mToCameraId));
  if (to == nullptr) {
    return;
  }
  mMotion.mMethod.IncrementTimer(mgr, dt, *to);
  mOrientation.mMethod.IncrementTimer(mgr, dt, *to);
  mFov.mMethod.IncrementTimer(mgr, dt, *to);
  state.mTransform.SetTranslation(InterpolatePosition(dt, camera, state, *to));
  InterpolateOrientation(mgr, dt, camera, *to, state);
  state.mVerticalFov =
      CAbsAngle::FromRadians(InterpolateFieldOfView(state, to->GetVerticalFOV().AsRadians()));
  state.mWatchedObject = to->GetWatchedObjectId();
  if (ReachedDuration()) {
    state.mFinished = true;
  }
}

inline CVector3f
CInterpolationCameraBehavior::RotateInterpolatePositionByTime(const CVector3f& from,
                                                              const CVector3f& to) const {
  const float rest = 1.f - mMotion.mMethod.CalculateInterpolationFactor();
  const CVector2f fromOffset(from.GetX() - mRotationPoint.GetX(), from.GetZ() - mRotationPoint.GetY());
  const CVector2f toOffset(to.GetX() - mRotationPoint.GetX(), to.GetZ() - mRotationPoint.GetY());
  const float fromDistance = fromOffset.Magnitude();
  const float toDistance = toOffset.Magnitude();
  const CVector2f fromDirection = fromOffset.AsNormalized();
  const CVector2f toDirection = toOffset.AsNormalized();
  const float toCos = AngleFromCos(toDirection.GetX());
  const CAbsAngle toAngle =
      CAbsAngle::FromRadians(toDirection.GetY() < 0.f ? 6.2831855f - toCos : toCos);
  const float side =
      toDirection.GetX() * fromDirection.GetY() - toDirection.GetY() * fromDirection.GetX();
  const float difference = CVector2f::GetAngleDiff(toDirection, fromDirection);
  const CAbsAngle angle = CAbsAngle::FromRadians(
      rest * CMath::FastFSel(side, difference, -difference) + toAngle.AsRadians());
  const CVector2f direction(cosf(angle.AsRadians()), sinf(angle.AsRadians()));
  const float distance = toDistance + rest * (fromDistance - toDistance);
  const float y = to.GetY() + rest * (from.GetY() - to.GetY());
  const CVector2f offset = direction * distance;
  return CVector3f(mRotationPoint.GetX() + offset.GetX(), y, offset.GetY() + mRotationPoint.GetY());
}

CVector3f CInterpolationCameraBehavior::InterpolatePosition(float dt, const CGameCamera& camera,
                                                            const SCameraState& state,
                                                            const CGameCamera& to) {
  const CVector3f target = to.GetPlacement().mTranslation;
  CVector3f result = state.mTransform.GetTranslation();
  switch (mMotion.mType) {
  case kMT_None:
  case kMT_Teleport:
    result = target;
    break;
  case kMT_Linear:
    result = LinearInterpolatePositionByTime(result, target);
    break;
  case kMT_Spline:
  case kMT_Path:
    result = SplineInterpolatePositionByTime(result, target);
    break;
  case kMT_Rotation:
    result = RotateInterpolatePositionByTime(camera.GetInitialState().mTransform.GetTranslation(), target);
    break;
  case kMT_RampUp:
    result = RampUpInterpolatePositionByTime(result, target);
    break;
  case kMT_Velocity:
    result = VelocityInterpolatePositionByTime(camera.GetInitialState().mTransform.GetTranslation(), target);
    break;
  case kMT_Convergence:
    result = ConvergeToPosition(dt, result, target);
    break;
  }
  return result;
}

static inline CAbsAngle InterpolateYaw(CAbsAngle from, CAbsAngle to, float t) {
  float direction = to.AsRadians() < from.AsRadians() ? -1.f : 1.f;
  float distance = __builtin_fabsf(to.AsRadians() - from.AsRadians());
  if (distance > CMath::skPi) {
    direction = -direction;
    distance = 6.2831855f - distance;
  }
  return CAbsAngle::FromRadians(from.AsRadians() + t * (direction * distance));
}

static inline CRelAngle InterpolateAngle(CRelAngle from, CRelAngle to, float t) {
  return CRelAngle::FromDegrees(from.AsDegrees() + t * (to.AsDegrees() - from.AsDegrees()));
}

void CInterpolationCameraBehavior::InterpolateOrientation(const CStateManager& mgr, float dt,
                                                          const CGameCamera& camera,
                                                          const CGameCamera& to,
                                                          SCameraState& state) {
  const CVector3f eye = state.mTransform.GetTranslation();
  const CTransform4f& target = to.GetPlacement().mTransform;
  switch (mOrientation.mType) {
  case kOT_None:
    state.mTransform =
        CTransform4f::LookAt(eye, eye + target.GetColumn(2), target.GetColumn(1), skLookAtTolerance);
    break;
  case kOT_Angle:
  case kOT_CurrentAngle:
    state.mTransform = OrientationInterpolateByAngle(state, target.GetColumn(2), mOrientation.mType);
    break;
  case kOT_WatchedObject:
    if (const ICameraTargetGOC* watched = to.GetWatchedObject(mgr)) {
      const CVector3f offset = watched->GetTargetMotion().GetPosition() - target.GetTranslation();
      if (!offset.IsNormalizable()) {
        return;
      }
      const CVector3f forward = target.GetColumn(2);
      const CVector3f lookAt =
          target.GetTranslation() + forward * CVector3f::Dot(forward, offset) - eye;
      if (!lookAt.IsNormalizable()) {
        return;
      }
      state.mTransform =
          OrientationInterpolateByAngle(state, lookAt.AsNormalized(), mOrientation.mType);
    } else {
      state.mTransform = OrientationInterpolateByAngle(state, target.GetColumn(2), kOT_CurrentAngle);
    }
    break;
  case kOT_DesiredLookAt: {
    const CVector3f offset = to.GetDesiredLookAtPosition() - to.GetPlacement().mTranslation;
    if (offset.IsNormalizable()) {
      state.mTransform =
          OrientationInterpolateByAngle(state, offset.AsNormalized(), mOrientation.mType);
    }
    break;
  }
  case kOT_EulerAngles: {
    const CTransform4f& start = camera.GetInitialState().mTransform;
    const CVector3f fromForward = start.GetColumn(2);
    const CVector3f toForward = target.GetColumn(2);
    const float t = mOrientation.mMethod.CalculateInterpolationFactor();
    const CAbsAngle fromYaw = NBlendUtils::get_yaw_from_forward_direction(CUnitVector3f(fromForward));
    const CAbsAngle toYaw = NBlendUtils::get_yaw_from_forward_direction(CUnitVector3f(toForward));
    const CAbsAngle yaw = InterpolateYaw(fromYaw, toYaw, t);
    const CRelAngle fromPitch =
        NBlendUtils::get_pitch_from_forward_direction(CUnitVector3f(fromForward));
    const CRelAngle toPitch = NBlendUtils::get_pitch_from_forward_direction(CUnitVector3f(toForward));
    const CRelAngle pitch = InterpolateAngle(fromPitch, toPitch, t);
    const CRelAngle fromRoll =
        NBlendUtils::get_roll_from_left_direction(CUnitVector3f(start.GetColumn(0)));
    const CRelAngle toRoll =
        NBlendUtils::get_roll_from_left_direction(CUnitVector3f(target.GetColumn(0)));
    const CRelAngle roll = InterpolateAngle(fromRoll, toRoll, t);

    const CQuaternion rollRotation =
        CQuaternion::AxisAngle(static_cast< const CUnitVector3f& >(CVector3f::skForwardVector), roll);
    const CQuaternion pitchRotation =
        CQuaternion::AxisAngle(static_cast< const CUnitVector3f& >(CVector3f::skLeftVector), pitch);
    const CQuaternion yawRotation = CQuaternion::AxisAngle(
        static_cast< const CUnitVector3f& >(CVector3f::skUpVector), CRelAngle::FromDegrees(yaw.AsDegrees()));
    const CQuaternion rotation = CQuaternion::Multiply(
        CQuaternion::Multiply(yawRotation, pitchRotation), rollRotation);
    const CVector3f forward = rotation.Transform(CVector3f::skForwardVector);
    const CVector3f left = rotation.Transform(CVector3f::skLeftVector);
    const CVector3f up = rotation.Transform(CVector3f::skUpVector);
    state.mTransform = CTransform4f(left.GetX(), up.GetX(), forward.GetX(), eye.GetX(), left.GetY(),
                                    up.GetY(), forward.GetY(), eye.GetY(), left.GetZ(), up.GetZ(),
                                    forward.GetZ(), eye.GetZ());
    break;
  }
  case kOT_Path:
    state.mTransform =
        CTransform4f::LookAt(eye, SplineInterpolateOrientationByTime(eye + target.GetColumn(2)),
                             CVector3f::skUpVector, skLookAtTolerance);
    break;
  case kOT_ConvergeAngle:
    state.mTransform = ConvergeToOrientation(dt, state.mTransform, target);
    break;
  case kOT_ConvergeLookAt:
    if (camera.GetState().mDesiredLookAtPosition.valid() &&
        to.GetState().mDesiredLookAtPosition.valid()) {
      const CVector3f lookAt = ConvergeLookAtPosition(dt, *camera.GetState().mDesiredLookAtPosition,
                                                      *to.GetState().mDesiredLookAtPosition);
      NCameraState::set_look_at_position(lookAt, state, CVector3f::skUpVector);
    } else {
      state.mTransform = target;
    }
    break;
  }
}

float CInterpolationCameraBehavior::InterpolateFieldOfView(const SCameraState& state, float fov) const {
  float from = state.mVerticalFov.AsRadians();
  switch (mFov.mType) {
  case kFT_Interpolate:
    from = mStartFov.AsRadians();
    [[fallthrough]];
  case kFT_InterpolateCurrent:
    return (from - fov) * (1.f - mFov.mMethod.CalculateInterpolationFactor()) + fov;
  default:
    return from;
  }
}

bool CInterpolationCameraBehavior::ReachedDuration() const {
  return mMotion.ReachedDuration() && mOrientation.ReachedDuration() && mFov.ReachedDuration();
}

void CInterpolationCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                         SCameraState& state) {}

void CInterpolationCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                             const CGameCamera& camera, SCameraState& state) {}

CTransform4f CInterpolationCameraBehavior::OrientationInterpolateByAngle(const SCameraState& state,
                                                                         const CVector3f& direction,
                                                                         EOrientationType type) {
  CTransform4f result = state.mTransform;
  const CVector3f eye = state.mTransform.GetTranslation();
  const float t = mOrientation.mMethod.CalculateInterpolationFactor();
  CVector3f flat = direction;
  flat.SetY(0.f);
  if (flat.IsNormalizable()) {
    CVector3f lookAt = direction;
    if (!mAligned) {
      const CVector3f forward = state.mTransform.GetColumn(2);
      const float cosAngle = CMath::Clamp(-1.f, CVector3f::Dot(forward, direction), 1.f);
      if (__builtin_fabsf(cosAngle) >= CGameCamera::skParallelCosine) {
        mAligned = true;
      } else {
        const float angle = type == kOT_CurrentAngle || type == kOT_WatchedObject
                                ? float(acos(double(cosAngle)))
                                : mStartAngle.AsRadians();
        const CQuaternion rotation = CQuaternion::ShortestRotationArcClamped(
            direction, forward, CRelAngle::FromRadians((1.f - t) * angle));
        lookAt = rotation.Transform(direction);
      }
    }
    result = CTransform4f::LookAt(eye, lookAt + eye, CVector3f::skUpVector, skLookAtTolerance);
  }
  return result;
}

CVector3f
CInterpolationCameraBehavior::SplineInterpolateOrientationByTime(const CVector3f& lookAt) const {
  if (mOrientationSpline.GetControlPointCount() != 0) {
    return mOrientationSpline.GetInterpolatedSplinePointByLength(
        mOrientation.mMethod.CalculateInterpolationFactor() * mOrientationSpline.GetLength());
  }
  return lookAt;
}

CTransform4f CInterpolationCameraBehavior::ConvergeToOrientation(float dt, const CTransform4f& from,
                                                                 const CTransform4f& to) const {
  const CVector3f toForward = to.GetColumn(2);
  const CVector3f fromForward = from.GetColumn(2);
  const float cosAngle = CVector3f::Dot(toForward, fromForward);
  if (cosAngle < CGameCamera::skParallelCosine) {
    const float angle = CRelAngle::FromRadians(float(acos(double(cosAngle)))).AsDegrees();
    const float rest = CMath::FastMin(angle, mOrientation.mConvergence->GetValue());
    mOrientation.mConvergence->SetValue(ZeroIfSmall(rest, skMinAngle));
    const float next = mOrientation.mConvergence->Update(dt);
    if (!(__builtin_fabsf(next) < skMinAngle)) {
      const CQuaternion rotation = CQuaternion::SafeShortestRotationArcClamped(
          toForward, fromForward, CRelAngle::FromDegrees(next));
      const CVector3f forward = rotation.Transform(toForward);
      const CVector3f eye = from.GetTranslation();
      return CTransform4f::LookAt(eye, eye + forward, CVector3f::skUpVector, skLookAtTolerance);
    }
  }
  return to;
}

CVector3f CInterpolationCameraBehavior::ConvergeLookAtPosition(float dt, const CVector3f& from,
                                                               const CVector3f& to) const {
  CVector3f result = to;
  CVector3f offset = from - to;
  if (offset.IsNormalizable()) {
    const float distance = offset.NormalizeWithMagnitude();
    const float rest = ZeroIfSmall(CMath::FastMin(distance, mOrientation.mConvergence->GetValue()),
                                   skMinDistance);
    if (rest > 0.f) {
      mOrientation.mConvergence->SetValue(rest);
      result = to + offset * mOrientation.mConvergence->Update(dt);
    }
  }
  return result;
}

CVector3f
CInterpolationCameraBehavior::LinearInterpolatePositionByTime(const CVector3f& from,
                                                              const CVector3f& to) const {
  const float t = mMotion.mMethod.CalculateInterpolationFactor();
  CVector3f offset = from - to;
  if (offset.IsNormalizable()) {
    const float distance = (1.f - t) * mStartDistance;
    if (offset.MagSquared() > distance * distance) {
      offset = offset.AsNormalized() * distance;
    }
  }
  return to + offset;
}

CVector3f CInterpolationCameraBehavior::SplineInterpolatePositionByTime(const CVector3f& from,
                                                                        const CVector3f& to) {
  if (mMotionSpline.GetControlPointCount() == 0) {
    return LinearInterpolatePositionByTime(from, to);
  }
  if (mMotion.mType == kMT_Spline) {
    const uint count = mMotionSpline.GetKnotCount();
    mMotionSpline.SetKnotAndControlPoint(count - 1, to, true);
    mMotionSpline.SetKnotAndControlPoint(count - 2, to, true);
    mMotionSpline.CalculateLength();
  }
  return mMotionSpline.GetInterpolatedSplinePointByLength(
      mMotion.mMethod.CalculateInterpolationFactor() * mMotionSpline.GetLength());
}

CVector3f
CInterpolationCameraBehavior::RampUpInterpolatePositionByTime(const CVector3f& from,
                                                              const CVector3f& to) const {
  const float t = mMotion.mMethod.CalculateInterpolationFactor();
  CVector3f offset = from - to;
  if (offset.IsNormalizable()) {
    const float distance = (1.f - t) * offset.Magnitude();
    offset = offset.AsNormalized() * distance;
  }
  return to + offset;
}

CVector3f
CInterpolationCameraBehavior::VelocityInterpolatePositionByTime(const CVector3f& from,
                                                                const CVector3f& to) const {
  const float t = mMotion.mMethod.CalculateInterpolationFactor();
  return (from + mVelocity * mMotion.mMethod.mTimer) * (1.f - t) + to * t;
}

CVector3f CInterpolationCameraBehavior::ConvergeToPosition(float dt, const CVector3f& from,
                                                           const CVector3f& to) const {
  CVector3f result = to;
  CVector3f offset = from - to;
  if (offset.IsNormalizable()) {
    const float distance = offset.NormalizeWithMagnitude();
    const float rest = CMath::FastMin(distance, mMotion.mConvergence->GetValue());
    mMotion.mConvergence->SetValue(ZeroIfSmall(rest, skMinDistance));
    result = to + offset * mMotion.mConvergence->Update(dt);
  }
  return result;
}

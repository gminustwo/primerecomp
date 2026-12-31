#include "MetroidPrime/Cameras/Behaviors/COrientationPathBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraState.hpp"
#include "MetroidPrime/Components/CCameraHintGOC.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/Components/CWaypointGOC.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrOrientationPathBehaviorData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"

COrientationPathBehavior::COrientationPathBehavior(const SLdrOrientationPathBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_Path)
, mData(data)
, mCompareId(kInvalidUniqueId)
, mPosition(0.f)
, mPercentage(0.f)
, mRange(0.f)
, mConvergence(LdrToConvergence(data.mConvergence))
, mOffset(data.mPathOffset)
, mForward(true) {
  if (mConvergence.get() != nullptr) {
    mConvergence->SetTarget(0.f);
  }
}

COrientationPathBehavior::~COrientationPathBehavior() {}

void COrientationPathBehavior::Initialize(CStateManager& mgr, const CGameCamera& camera) {
  if (const CCameraHintGOC* hint = CCameraHintGOC::CastToConstPtr(
          mgr.GetObjectManager().GetComponentById(camera.GetCameraHintId()))) {
    mCompareId = hint->GetComparisonObject(mgr, CCameraHintGOC::kCO_Orientation);
  }
}

void COrientationPathBehavior::Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) {
  ResetFromCameraState(mgr, camera.GetState(), camera, state);
}

void COrientationPathBehavior::ResetFromCameraState(CStateManager& mgr, const SCameraState& from,
                               const CGameCamera& camera, SCameraState& state) {
  mOffset.Reset();
  if (mConvergence.get() != nullptr) {
    mConvergence->Reset();
  }
  if (mOffset.GetMethod() == NPathBehavior::CPathOffset::kM_Direction) {
    const CPathControlGOC* path = camera.GetCameraPath(mgr, NCameraData::kCPT_Position);
    const ICameraTargetGOC* target = GetCompareTarget(mgr, state);
    if (path != nullptr && target != nullptr) {
      const float position = path->GetSpline().FindClosestLengthOnSpline(
          0.f, target->GetLookAtPosition(mgr, camera));
      const float last =
          path->GetSpline().FindClosestLengthOnSpline(0.f, from.mTransform.GetColumn(3));
      mForward = position <= last;
      mOffset.Update(target, 0.f, position, position, mForward);
    }
  }
  mPercentage = 0.f;
  if (UpdateComparePercentageAndCheckFinished(mgr, camera, 0.f, state)) {
    state.mFinished = true;
  }
  mPosition = GetDesiredPathPosition(mgr, camera);
  SetCameraLookAt(mgr, camera, state);
}

void COrientationPathBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                    SCameraState& state) {
  ResetFromCameraState(mgr, from.GetState(), camera, state);
}

void COrientationPathBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) {
  const float lastPercentage = mPercentage;
  const float lastRange = mRange;
  if (UpdateComparePercentageAndCheckFinished(mgr, camera, dt, state)) {
    state.mFinished = true;
  }
  mOffset.Update(GetCompareTarget(mgr, state), dt, mPercentage * mRange,
                 lastPercentage * lastRange, mForward);
  float position = GetDesiredPathPosition(mgr, camera);
  if (mConvergence.get() != nullptr) {
    const float distance = position - mPosition;
    mConvergence->SetValue(__builtin_fabsf(distance));
    const float left = mConvergence->Update(dt);
    position -= distance >= 0.f ? left : -left;
  }
  mPosition = position;
  SetCameraLookAt(mgr, camera, state);
}

bool COrientationPathBehavior::UpdateComparePercentageAndCheckFinished(const CStateManager& mgr,
                                                  const CGameCamera& camera, float dt,
                                                  const SCameraState& state) {
  const CPathControlGOC* path = camera.GetCameraPath(mgr, NCameraData::kCPT_Compare);
  const ICameraTargetGOC* target = GetCompareTarget(mgr, state);
  float percentage = 0.f;
  float range = 0.f;
  NPathBehavior::get_compare_percentage(
      mgr, camera, state, path, target, NPathBehavior::EPositionMethod(mData.mPathPositionMethod),
      mPercentage, 0.f, dt, percentage, range);
  mPercentage = percentage;
  mRange = range;
  return percentage >= 1.f && mData.mCutWhenFinished;
}

const ICameraTargetGOC* COrientationPathBehavior::GetCompareTarget(const CStateManager& mgr,
                                              const SCameraState& state) const {
  return CGameCamera::GetWatchedObjectById(
      mgr, mCompareId != kInvalidUniqueId ? mCompareId : state.mWatchedObject);
}

// How far along the path the camera would be if it did not take its time.
float COrientationPathBehavior::GetDesiredPathPosition(const CStateManager& mgr, const CGameCamera& camera) const {
  float position = mPosition;
  if (const CPathControlGOC* path = camera.GetCameraPath(mgr, NCameraData::kCPT_Orientation)) {
    const float range = mData.mUseSplineTime ? mData.mSpline.GetMaxTime() : mRange;
    position =
        mData.mSpline.EvaluateAt(range * mPercentage, nullptr) * path->GetSpline().GetLength();
  }
  return position + mOffset.GetOffset();
}

void COrientationPathBehavior::SetCameraLookAt(const CStateManager& mgr, const CGameCamera& camera,
                          SCameraState& state) {
  if (const CPathControlGOC* path = camera.GetCameraPath(mgr, NCameraData::kCPT_Orientation)) {
    mPosition = path->GetSpline().ValidateLength(mPosition);
    CVector3f position = path->GetSpline().GetInterpolatedSplinePointByLength(mPosition);
    if (mData.mUseWaypointTransforms) {
      AdjustLookAtByWaypointTransform(mgr, *path, position);
    }
    NCameraState::set_look_at_position(position, state, CVector3f::skUpVector);
  }
}

// Where the waypoints look, instead of at the path itself.
void COrientationPathBehavior::AdjustLookAtByWaypointTransform(const CStateManager& mgr, const CPathControlGOC& path,
                                          CVector3f& position) {
  const CMotionSpline& spline = path.GetSpline();
  const uint knot = spline.GetKnotIndexByLength(mPosition);
  uint next = spline.IsClosed() ? 0 : knot;
  if (knot + 1 < spline.GetKnotCount()) {
    next = knot + 1;
  }
  const CStateManagerObject& objects = mgr.GetObjectManager();
  CVector3f direction =
      CWaypointGOC::CastToConstPtr(objects.GetComponentById(path.GetWaypointIds()[knot]))
          ->GetTransform(objects)
          .GetColumn(2);
  if (next != knot) {
    const CVector3f nextDirection =
        CWaypointGOC::CastToConstPtr(objects.GetComponentById(path.GetWaypointIds()[next]))
            ->GetTransform(objects)
            .GetColumn(2);
    const float start = spline.GetKnotLength(knot);
    const float length = spline.GetKnotLength(next) - start;
    if (length != 0.f) {
      const float t = CMath::Clamp(0.f, (mPosition - start) / length, 1.f);
      direction = nextDirection * t + direction * (1.f - t);
      direction.Normalize();
    }
  }
  position = direction * 10.f + position;
}

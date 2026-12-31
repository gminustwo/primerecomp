#include "MetroidPrime/Cameras/Behaviors/CPathPositionBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/CCameraHintGOC.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathPositionBehaviorData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"

CPathPositionBehavior::CPathPositionBehavior(const SLdrPathPositionBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_Path)
, mData(data)
, mCompareId(kInvalidUniqueId)
, mPosition(0.f)
, mPercentage(0.f)
, mRange(0.f)
, mConvergence(LdrToConvergence(data.mConvergence))
, mOffset(data.mPathOffset)
, mForward(true)
, mOffsetScale(1.f) {
  if (mConvergence.get() != nullptr) {
    mConvergence->SetTarget(0.f);
  }
}

CPathPositionBehavior::~CPathPositionBehavior() {}

void CPathPositionBehavior::Initialize(CStateManager& mgr, const CGameCamera& camera) {
  if (const CCameraHintGOC* hint = CCameraHintGOC::CastToConstPtr(
          mgr.GetObjectManager().GetComponentById(camera.GetCameraHintId()))) {
    mCompareId = hint->GetComparisonObject(mgr, CCameraHintGOC::kCO_Position);
  }
}

void CPathPositionBehavior::Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) {
  ResetFromCameraState(mgr, camera.GetState(), camera, state);
}

void CPathPositionBehavior::ResetFromCameraState(CStateManager& mgr, const SCameraState& from,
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
  UpdatePerpendicularDistanceScalar(mgr, camera, state);
  mPercentage = 0.f;
  mOffsetScale = 1.f;
  if (UpdateComparePercentageAndCheckFinished(mgr, camera, 0.f, state)) {
    state.mFinished = true;
  }
  mPosition = GetDesiredPathPosition(mgr, camera);
  SetCameraPosition(mgr, camera, state);
}

void CPathPositionBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                    SCameraState& state) {
  ResetFromCameraState(mgr, from.GetState(), camera, state);
}

void CPathPositionBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) {
  const float lastPercentage = mPercentage;
  const float lastRange = mRange;
  if (UpdateComparePercentageAndCheckFinished(mgr, camera, dt, state)) {
    state.mFinished = true;
  }
  mOffset.Update(GetCompareTarget(mgr, state), dt, mPercentage * mRange,
                 lastPercentage * lastRange, mForward);
  UpdatePerpendicularDistanceScalar(mgr, camera, state);
  float position = GetDesiredPathPosition(mgr, camera);
  if (mConvergence.get() != nullptr) {
    const float distance = position - mPosition;
    mConvergence->SetValue(__builtin_fabsf(distance));
    const float left = mConvergence->Update(dt);
    position -= distance >= 0.f ? left : -left;
  }
  mPosition = position;
  SetCameraPosition(mgr, camera, state);
}

bool CPathPositionBehavior::UpdateComparePercentageAndCheckFinished(const CStateManager& mgr,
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

const ICameraTargetGOC* CPathPositionBehavior::GetCompareTarget(const CStateManager& mgr,
                                              const SCameraState& state) const {
  return CGameCamera::GetWatchedObjectById(
      mgr, mCompareId != kInvalidUniqueId ? mCompareId : state.mWatchedObject);
}

// The farther the target is from the path, the less the offset can count.
void CPathPositionBehavior::UpdatePerpendicularDistanceScalar(CStateManager& mgr, const CGameCamera& camera,
                                            SCameraState& state) {
  if (!mData.mScaleOffsetByDistance) {
    return;
  }
  const CPathControlGOC* path = camera.GetCameraPath(mgr, NCameraData::kCPT_Position);
  const ICameraTargetGOC* target = GetCompareTarget(mgr, state);
  if (path == nullptr || target == nullptr) {
    return;
  }
  const CVector3f position = target->GetLookAtPosition(mgr, camera);
  const CVector3f nearest = path->GetSpline().GetInterpolatedSplinePointByLength(
      path->GetSpline().FindClosestLengthOnSpline(0.f, position));
  CVector3f offset = nearest - position;
  offset.SetY(0.f);
  mOffsetScale =
      1.f - CMath::Clamp(0.f, mData.mDistanceSpline.EvaluateAt(offset.Magnitude(), nullptr), 1.f);
}

// How far along the path the camera would be if it did not take its time.
float CPathPositionBehavior::GetDesiredPathPosition(const CStateManager& mgr, const CGameCamera& camera) const {
  float position = mPosition;
  if (const CPathControlGOC* path = camera.GetCameraPath(mgr, NCameraData::kCPT_Position)) {
    const float range = mData.mUseSplineTime ? mData.mSpline.GetMaxTime() : mRange;
    position =
        mData.mSpline.EvaluateAt(range * mPercentage, nullptr) * path->GetSpline().GetLength();
  }
  return position + mOffsetScale * mOffset.GetOffset();
}

void CPathPositionBehavior::SetCameraPosition(const CStateManager& mgr, const CGameCamera& camera,
                            SCameraState& state) {
  if (const CPathControlGOC* path = camera.GetCameraPath(mgr, NCameraData::kCPT_Position)) {
    mPosition = path->GetSpline().ValidateLength(mPosition);
    state.mTransform.SetTranslation(
        path->GetSpline().GetInterpolatedSplinePointByLength(mPosition));
  }
}

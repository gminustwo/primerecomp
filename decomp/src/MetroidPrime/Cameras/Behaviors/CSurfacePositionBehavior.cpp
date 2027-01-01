#include "MetroidPrime/Cameras/Behaviors/CSurfacePositionBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/Components/CSurfaceControlGOC.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSurfacePositionBehaviorData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"

// How far along the path something is, from 0 to 1.
static inline float GetPathFraction(const CPathControlGOC* path, float length) {
  if (path == nullptr) {
    return 0.f;
  }
  return CMath::Clamp(0.f, length * FastReciprocalF(path->GetSpline().GetLength()), 1.f);
}

CSurfacePositionBehavior::CSurfacePositionBehavior(const SLdrSurfacePositionBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_SurfacePosition)
, mData(data)
, mConvergence(LdrToConvergence(data.mConvergence))
, mPathLength(0.f) {}

CSurfacePositionBehavior::~CSurfacePositionBehavior() {}

void CSurfacePositionBehavior::Initialize(CStateManager& mgr, const CGameCamera& camera) {}

void CSurfacePositionBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                     SCameraState& state) {
  if (mConvergence.get() != nullptr) {
    mConvergence->ResetToValue(0.f);
  }
  mPosition.clear();
  Update(mgr, 0.01f, camera, state);
}

// Where the camera would be if the surface did not matter.
CVector3f CSurfacePositionBehavior::CalculateTargetOffset(CStateManager& mgr,
                                                          const CGameCamera& camera,
                                                          const ICameraTargetGOC& target,
                                                          const CPathControlGOC* path) const {
  const CVector3f position =
      NCameraTarget::get_target_look_at(mgr, camera, target.GetUniqueId(),
                                        NCameraTarget::ELookAtType(mData.mLookAtType));
  CVector3f offset(0.f, 0.f, 0.f);
  const float t = GetPathFraction(path, mPathLength);
  offset.SetX(mData.mOffsetX.EvaluateAt(t, nullptr));
  offset.SetY(mData.mOffsetY.EvaluateAt(t, nullptr));
  offset.SetZ(mData.mOffsetZ.EvaluateAt(t, nullptr));
  const CTransform4f& xf =
      mData.mUseTargetSpace ? target.GetTransform(mgr) : camera.GetArea()->GetTransform();
  return position + xf.Rotate(offset);
}

CVector2f
CSurfacePositionBehavior::CalculateNormalizedSurfaceOffset(const CPathControlGOC* path) const {
  const float t = GetPathFraction(path, mPathLength);
  const float x = mData.mSurfaceOffsetX.EvaluateAt(t, nullptr);
  const float y = mData.mSurfaceOffsetY.EvaluateAt(t, nullptr);
  return CVector2f(x, y);
}

void CSurfacePositionBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                         const CGameCamera& camera, SCameraState& state) {
  Reset(mgr, camera, state);
}

void CSurfacePositionBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                      SCameraState& state) {
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  if (target == nullptr) {
    return;
  }
  CVector3f position = state.mTransform.GetColumn(3);
  const CPathControlGOC* path = camera.GetCameraPath(mgr, NCameraData::kCPT_Compare);
  if (path != nullptr) {
    mPathLength = path->GetSpline().FindClosestLengthOnSpline(
        mPathLength, target->GetLookAtPosition(mgr, camera));
  }
  const CSurfaceControlGOC* surface = CSurfaceControlGOC::CastToConstPtr(
      mgr.GetObjectManager().GetComponentById(camera.GetCameraObjectId(NCameraData::kCLO_First)));
  if (surface != nullptr) {
    const CVector3f desired = CalculateTargetOffset(mgr, camera, *target, path);
    if (!mPosition.valid()) {
      mPosition = desired;
    } else {
      const CVector3f offset = *mPosition - desired;
      if (offset.IsNormalizable()) {
        const float length = offset.Magnitude();
        if (__builtin_fabsf(length - 0.1f) < 1e-5f || mConvergence.get() == nullptr) {
          mPosition = desired;
        } else {
          mConvergence->SetTarget(0.f);
          mConvergence->SetValue(length);
          const CVector3f direction = offset.AsNormalized();
          mPosition = desired + direction * mConvergence->Update(dt);
        }
      }
    }
    const CVector2f surfaceOffset = CalculateNormalizedSurfaceOffset(path);
    if (__builtin_fabsf(CVector2f::Dot(surfaceOffset, surfaceOffset)) < 1e-5f) {
      position = surface->GetClosestPoint(*mPosition);
    } else {
      position = surface->GetClosestPointWithNormalizedOffset(*mPosition, surfaceOffset);
    }
  }
  state.mTransform.SetTranslation(position);
}

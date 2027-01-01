#include "MetroidPrime/Cameras/Behaviors/CMoveSurfaceToTargetCameraBehavior.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/CSurfaceControlGOC.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMoveSurfaceToTargetBehaviorData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"

CMoveSurfaceToTargetCameraBehavior::CMoveSurfaceToTargetCameraBehavior(
    const SLdrMoveSurfaceToTargetBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_MoveSurfaceToTarget)
, mData(data)
, mMove(data.mMove ? LdrToConvergence(data.mMoveConvergence) : nullptr)
, mTurn(mData.mTurn ? LdrToConvergence(data.mTurnConvergence) : nullptr) {}

CMoveSurfaceToTargetCameraBehavior::~CMoveSurfaceToTargetCameraBehavior() {}

void CMoveSurfaceToTargetCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                               SCameraState& state) {
  CSurfaceControlGOC* surface = CSurfaceControlGOC::CastToPtr(
      mgr.ObjectManager().ComponentById(camera.GetCameraObjectId(NCameraData::kCLO_First)));
  if (surface == nullptr) {
    return;
  }
  CTransform4f current = surface->EntityGOC()->Placement().mTransform;
  current.MakeUpright();
  surface->EntityGOC()->SetTransform(GetDesiredSurfaceTransform(mgr, current, state));
  if (mMove.get() != nullptr) {
    mMove->Reset();
  }
  if (mTurn.get() != nullptr) {
    mTurn->Reset();
  }
}

CTransform4f CMoveSurfaceToTargetCameraBehavior::GetDesiredSurfaceTransform(
    CStateManager& mgr, const CTransform4f& current, const SCameraState& state) const {
  CTransform4f desired = current;
  if (const ICameraTargetGOC* target =
          CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject)) {
    CTransform4f xf = target->EntityGOC()->Placement().mTransform;
    xf.MakeUpright();
    if (mData.mMove && mData.mTurn) {
      desired = xf;
    } else if (mData.mMove) {
      desired.SetTranslation(xf.GetColumn(3));
    } else if (mData.mTurn) {
      desired.SetRotation(xf.GetRotation());
    }
  }
  return desired;
}

void CMoveSurfaceToTargetCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                                   const CGameCamera& camera,
                                                   SCameraState& state) {
  Reset(mgr, camera, state);
}

void CMoveSurfaceToTargetCameraBehavior::Update(CStateManager& mgr, float dt,
                                                const CGameCamera& camera, SCameraState& state) {
  CSurfaceControlGOC* surface = CSurfaceControlGOC::CastToPtr(
      mgr.ObjectManager().ComponentById(camera.GetCameraObjectId(NCameraData::kCLO_First)));
  if (surface == nullptr) {
    return;
  }
  CTransform4f current = surface->EntityGOC()->Placement().mTransform;
  current.MakeUpright();
  CTransform4f desired = GetDesiredSurfaceTransform(mgr, current, state);
  if (mMove.get() != nullptr) {
    const CVector3f offset = desired.GetColumn(3) - current.GetColumn(3);
    if (offset.IsNormalizable()) {
      CVector3f direction = offset;
      mMove->SetValue(direction.NormalizeWithMagnitude());
      const float left = mMove->Update(dt);
      desired.SetTranslation(desired.GetColumn(3) - direction * left);
    }
  }
  if (mTurn.get() != nullptr) {
    mTurn->SetValue(CVector3f::GetAngleDiff(current.GetColumn(2), desired.GetColumn(2)));
    // The game makes this rotation and never uses it, so the surface turns at once.
    CTransform4f::RotateY(CRelAngle::FromRadians(mTurn->Update(dt)));
  }
  surface->EntityGOC()->SetTransform(desired);
}

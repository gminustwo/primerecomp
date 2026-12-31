#include "MetroidPrime/Cameras/Behaviors/COrbitLookAtBehavior.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraState.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrOrbitLookAtBehaviorData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"

COrbitLookAtBehavior::COrbitLookAtBehavior(const SLdrOrbitLookAtBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_OrbitLookAt)
, mData(data)
, mTurnSpeed(data.mTurnTime > 0.f ? 360.f / data.mTurnTime : 60.f)
, mSkip(false)
, mDistance(LdrToConvergence(data.mDistanceConvergence))
, mHeight(LdrToConvergence(data.mHeightConvergence)) {
  if (mData.mReverse) {
    mTurnSpeed = -mTurnSpeed;
  }
}

COrbitLookAtBehavior::~COrbitLookAtBehavior() {}

static inline void SetState(const CVector3f& lookAt, CVector3f direction, float distance,
                            float height, SCameraState& state) {
  direction.SetY(0.f);
  direction.Normalize();
  const CVector3f position(distance * direction.GetX() + lookAt.GetX(), height + lookAt.GetY(),
                           distance * direction.GetZ() + lookAt.GetZ());
  NCameraState::set_look_at_position(lookAt, state, CVector3f::skUpVector);
  NCameraState::set_translation_adjust_for_look_at(position, state, CVector3f::skUpVector);
}

void COrbitLookAtBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                 SCameraState& state) {
  mSkip = false;
  mDistance->ResetToValue(mData.mDistance);
  mHeight->ResetToValue(mData.mHeight);
  if (const ICameraTargetGOC* target =
          CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject)) {
    const CVector3f lookAt = target->GetLookAtPosition(mgr, camera);
    SetState(lookAt, -target->GetTransform(mgr).GetColumn(2), mData.mDistance, mData.mHeight,
             state);
  }
}

void COrbitLookAtBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                     const CGameCamera& camera, SCameraState& state) {
  mSkip = false;
  mDistance->ResetToValue(mData.mDistance);
  mHeight->ResetToValue(mData.mHeight);
  if (const ICameraTargetGOC* target =
          CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject)) {
    const CVector3f lookAt = target->GetLookAtPosition(mgr, camera);
    SetState(lookAt, NCameraState::get_desired_position(from.GetState()) - lookAt,
             mData.mDistance, mData.mHeight, state);
  }
}

void COrbitLookAtBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                  SCameraState& state) {
  if (mSkip) {
    state.mFinished = true;
  }
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  if (target == nullptr) {
    return;
  }
  const CVector3f lookAt = target->GetLookAtPosition(mgr, camera);
  const CVector3f toLookAt = lookAt - state.mTransform.GetColumn(3);
  CVector3f forward = state.mTransform.GetColumn(2);
  forward.SetY(0.f);
  forward.Normalize();
  mDistance->SetValue(CVector3f::Dot(toLookAt, forward));
  mDistance->SetTarget(mData.mDistance);
  const float distance = mDistance->Update(dt);
  mHeight->SetValue(-toLookAt.GetY());
  mHeight->SetTarget(mData.mHeight);
  const float height = mHeight->Update(dt);
  const CVector3f turned =
      CTransform4f::RotateY(CRelAngle::FromDegrees(mTurnSpeed * dt)).Rotate(forward);
  SetState(lookAt, -turned, distance, height, state);
}

void COrbitLookAtBehavior::ProcessInput(CStateManager& mgr, const CFinalInput& input,
                                        const CGameCamera& camera) {
  if (mgr.GetCommandFrame().GetDigitalHeldInput(mData.mSkipCommand, input,
                                                CCommandFrame::kFM_Filtered)) {
    mSkip = true;
  }
}

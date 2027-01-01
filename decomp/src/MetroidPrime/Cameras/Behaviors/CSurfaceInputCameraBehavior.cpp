#include "MetroidPrime/Cameras/Behaviors/CSurfaceInputCameraBehavior.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraState.hpp"
#include "MetroidPrime/Components/CSurfaceControlGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSurfaceInputBehaviorData.hpp"

// What the point on the surface is for. The names are guesses.
enum ESurfaceInputType { kSIT_Position, kSIT_LookAt };

CSurfaceInputCameraBehavior::CSurfaceInputCameraBehavior(const SLdrSurfaceInputBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_SurfaceInput)
, mData(data)
, mHorizontal(ICameraDataInput::BuildFromScriptData(
      reinterpret_cast< const rstl::rc_ptr< SLdrICameraDataInput >& >(data.mHorizontalInput)))
, mVertical(ICameraDataInput::BuildFromScriptData(
      reinterpret_cast< const rstl::rc_ptr< SLdrICameraDataInput >& >(mData.mVerticalInput))) {}

CSurfaceInputCameraBehavior::~CSurfaceInputCameraBehavior() {}

void CSurfaceInputCameraBehavior::Initialize(CStateManager& mgr, const CGameCamera& camera) {
  CCameraBehavior::Initialize(mgr, camera);
  if (mHorizontal.get() != nullptr) {
    mHorizontal->Initialize(mgr, camera);
  }
  if (mVertical.get() != nullptr) {
    mVertical->Initialize(mgr, camera);
  }
}

void CSurfaceInputCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                        SCameraState& state) {
  if (mHorizontal.get() != nullptr) {
    mHorizontal->ResetValue(mgr, camera, state);
  }
  if (mVertical.get() != nullptr) {
    mVertical->ResetValue(mgr, camera, state);
  }
  ComputeTransform(mgr, camera, state);
}

void CSurfaceInputCameraBehavior::ComputeTransform(CStateManager& mgr, const CGameCamera& camera,
                                                   SCameraState& state) const {
  const CSurfaceControlGOC* surface = CSurfaceControlGOC::CastToConstPtr(
      mgr.GetObjectManager().GetComponentById(camera.GetCameraObjectId(NCameraData::kCLO_First)));
  if (surface == nullptr) {
    return;
  }
  const CVector3f position = surface->GetWorldSpacePoint(GetNormalizedPoint());
  switch (ESurfaceInputType(mData.mSurfaceInputBehaviorType)) {
  case kSIT_Position:
    NCameraState::set_translation_adjust_for_look_at(position, state, CVector3f::skUpVector);
    break;
  case kSIT_LookAt:
    NCameraState::set_look_at_position(position, state, CVector3f::skUpVector);
    break;
  }
}

void CSurfaceInputCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                            const CGameCamera& camera, SCameraState& state) {
  Reset(mgr, camera, state);
}

void CSurfaceInputCameraBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                         SCameraState& state) {
  if (mHorizontal.get() != nullptr) {
    mHorizontal->ComputeValue(mgr, camera, state, dt);
  }
  if (mVertical.get() != nullptr) {
    mVertical->ComputeValue(mgr, camera, state, dt);
  }
  ComputeTransform(mgr, camera, state);
}

void CSurfaceInputCameraBehavior::Cleanup(CStateManager& mgr, const CGameCamera& camera) {
  if (mHorizontal.get() != nullptr) {
    mHorizontal->Cleanup(mgr);
  }
  if (mVertical.get() != nullptr) {
    mVertical->Cleanup(mgr);
  }
}

CVector2f CSurfaceInputCameraBehavior::GetNormalizedPoint() const {
  const float x = mData.mHorizontalSpline.EvaluateAt(
      mHorizontal.get() != nullptr ? mHorizontal->GetValue() : 0.f, nullptr);
  const float y = mData.mVerticalSpline.EvaluateAt(
      mVertical.get() != nullptr ? mVertical->GetValue() : 0.f, nullptr);
  return CVector2f(x, y);
}

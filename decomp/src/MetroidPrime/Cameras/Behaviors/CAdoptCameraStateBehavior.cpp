#include "MetroidPrime/Cameras/Behaviors/CAdoptCameraStateBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAdoptCameraStateBehaviorData.hpp"
#include "libm.h"

CAdoptCameraStateBehavior::CAdoptCameraStateBehavior(const SLdrAdoptCameraStateBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_AdoptCameraState), mData(data) {}

CAdoptCameraStateBehavior::~CAdoptCameraStateBehavior() {}

void CAdoptCameraStateBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                      SCameraState& state) {
  SetupFromState(mgr.DisplayManager()->CameraManager()->GetCurrentCamera(mgr)->GetState(), state);
}

void CAdoptCameraStateBehavior::SetupFromState(const SCameraState& from, SCameraState& state) {
  if (mData.mAdoptOrientation) {
    state.mTransform.SetRotation(from.mTransform);
    if (mData.mLimitPitch) {
      const float height = state.mTransform.Get(1, 2);
      const float angle = float(asin(double(__builtin_fabsf(height))));
      const float pitch = height >= 0.f ? -angle : angle;
      const float limited = CMath::Clamp(CRelAngle::FromDegrees(mData.mMinPitch).AsRadians(), pitch,
                                         CRelAngle::FromDegrees(mData.mMaxPitch).AsRadians());
      if (!(__builtin_fabsf(limited - pitch) < 1e-5f)) {
        state.mTransform.RotateLocalX(CRelAngle::FromRadians(limited - pitch));
      }
    }
  }
  if (mData.mAdoptPosition) {
    state.mTransform.SetTranslation(from.mTransform.GetColumn(3));
    if (mData.mLocalOffset) {
      state.mTransform.AddTranslation(state.mTransform.Rotate(mData.mOffset));
    } else {
      state.mTransform.AddTranslation(mData.mOffset);
    }
  }
  if (mData.mAdoptFOV) {
    state.mVerticalFov = from.mVerticalFov;
  }
  if (mData.mAdoptLookAt) {
    state.mDesiredLookAtPosition = from.mDesiredLookAtPosition;
  }
  if (mData.mAdoptClipPlanes) {
    state.mClipFar = from.mClipFar;
    state.mClipNear = from.mClipNear;
  }
}

void CAdoptCameraStateBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                          const CGameCamera& camera, SCameraState& state) {
  SetupFromState(from.GetState(), state);
}

void CAdoptCameraStateBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                       SCameraState& state) {}

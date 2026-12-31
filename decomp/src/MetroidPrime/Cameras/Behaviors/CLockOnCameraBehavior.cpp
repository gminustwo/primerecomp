#include "MetroidPrime/Cameras/Behaviors/CLockOnCameraBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLockOnCameraBehaviorData.hpp"
#include "libm.h"

CLockOnCameraBehavior::CLockOnCameraBehavior(const SLdrLockOnCameraBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_LockOn), mData(data) {}

CLockOnCameraBehavior::~CLockOnCameraBehavior() {}

void CLockOnCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                  SCameraState& state) {
  SetDesiredTransform(mgr, camera, state);
}

// Behind the target, on the line from what it circles, turned so that this is within a part of the
// frame.
void CLockOnCameraBehavior::SetDesiredTransform(CStateManager& mgr, const CGameCamera& camera,
                                                SCameraState& state) {
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  if (target == nullptr) {
    const CEntityGOC* player = mgr.GameData()->GetPlayer();
    if (player == nullptr) {
      return;
    }
    target = CGameCamera::GetWatchedObjectById(
        mgr, player->GetFirstComponentByInterfaceType(mgr.GetObjectManager(),
                                                      EComponentInterfaceType(0x7aa90231)));
    if (target == nullptr) {
      return;
    }
  }
  const rstl::optional_object< CVector3f > orbit = target->GetOrbitLookAtPosition(mgr);
  if (!orbit.valid()) {
    return;
  }
  const CVector3f position = target->GetLookAtPosition(mgr, camera);
  CVector3f forward(orbit->GetX() - position.GetX(), 0.f, orbit->GetZ() - position.GetZ());
  const bool isAbove = !forward.IsNormalizable();
  if (isAbove) {
    forward = CVector3f(state.mTransform.Get(0, 2), 0.f, state.mTransform.Get(2, 2));
  }
  if (!isAbove || forward.IsNormalizable()) {
    forward.Normalize();
  } else {
    forward = CVector3f::skForwardVector;
  }
  CTransform4f xf = CTransform4f::FromColumns(
      -CVector3f::Cross(forward, CVector3f::skUpVector), CVector3f::skUpVector, forward,
      position);
  xf.SetTranslation(xf * CVector3f(-mData.mSideOffset, mData.mHeightOffset, -mData.mDistance));
  xf.RotateLocalY(CRelAngle::FromDegrees(mData.mYaw));
  xf.RotateLocalX(CRelAngle::FromDegrees(-mData.mPitch));

  const CVector3f toOrbit = *orbit - xf.GetColumn(3);
  const float distance = CVector3f::Dot(toOrbit, xf.GetColumn(2));
  const float screenHeight =
      NCameraData::get_verticalscreensize_at_distance(state.mVerticalFov, distance);
  const float height = CVector3f::Dot(toOrbit, xf.GetColumn(1));
  const float lowest = screenHeight * (mData.mMinScreenHeight - 0.5f);
  const float highest = screenHeight * (mData.mMaxScreenHeight - 0.5f);
  if (height < lowest || highest < height) {
    const float excess = height - (height < lowest ? lowest : highest);
    const float pitch = float(atan2(double(excess), double(screenHeight)));
    const float turn =
        CMath::Clamp(CRelAngle::FromDegrees(mData.mMinPitch - mData.mPitch).AsRadians(), pitch,
                     CRelAngle::FromDegrees(mData.mMaxPitch - mData.mPitch).AsRadians());
    xf.RotateLocalX(CRelAngle::FromRadians(-turn));
  }
  state.mDesiredLookAtPosition = xf.GetColumn(3) + xf.GetColumn(2) * distance;
  state.mTransform = xf;
}

void CLockOnCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                      const CGameCamera& camera, SCameraState& state) {
  Reset(mgr, camera, state);
}

void CLockOnCameraBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                   SCameraState& state) {
  SetDesiredTransform(mgr, camera, state);
}

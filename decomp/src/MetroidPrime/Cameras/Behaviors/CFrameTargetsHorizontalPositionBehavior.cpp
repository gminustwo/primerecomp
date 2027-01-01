#include "MetroidPrime/Cameras/Behaviors/CFrameTargetsHorizontalPositionBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/Cameras/Behaviors/CSidescrollerTrackingBehavior.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraBuilder.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFrameTargetsData.hpp"

CFrameTargetsHorizontalPositionBehavior::CFrameTargetsHorizontalPositionBehavior(
    const SLdrFrameTargetsData& data)
: CCameraBehavior(NCameraData::kCBT_FrameTargetsHorizontalPosition)
, mData(data)
, mTracking(nullptr) {}

CFrameTargetsHorizontalPositionBehavior::~CFrameTargetsHorizontalPositionBehavior() {}

void CFrameTargetsHorizontalPositionBehavior::Initialize(CStateManager& mgr,
                                                         const CGameCamera& camera) {
  if (const CCameraBehavior* tracking = NCameraBuilder::get_behavior(
          camera.GetBehaviors(), NCameraData::kCBT_SidescrollerTracking)) {
    mTracking = static_cast< const CSidescrollerTrackingBehavior* >(tracking);
  }
}

void CFrameTargetsHorizontalPositionBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                                    SCameraState& state) {
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  if (target == nullptr) {
    return;
  }
  const CVector3f right = -state.mTransform.GetColumn(0);
  CVector3f position = target->GetLookAtPosition(mgr, camera);
  if (mTracking != nullptr && mTracking->GetMultiplayerInfo().HasOtherTargets()) {
    const CAABox& bounds = mTracking->GetMultiplayerInfo().GetBounds();
    const float t = (mData.mBias + 1.f) * 0.5f;
    position = (bounds.GetMaxPoint() - bounds.GetMinPoint()) * t + bounds.GetMinPoint();
    if (mData.mLimitOffset) {
      const float offset =
          CVector3f::Dot(position - target->GetTargetMotion().GetPosition(), right);
      const float limited = CMath::Clamp(-mData.mMaxOffset, offset, mData.mMaxOffset);
      position = position - right * (offset - limited);
    }
  }
  const float offset = CVector3f::Dot(position - state.mTransform.GetColumn(3), right);
  state.mTransform.AddTranslation(right * offset);
}

void CFrameTargetsHorizontalPositionBehavior::ResetFrom(CStateManager& mgr,
                                                        const CGameCamera& from,
                                                        const CGameCamera& camera,
                                                        SCameraState& state) {
  Reset(mgr, camera, state);
}

void CFrameTargetsHorizontalPositionBehavior::Update(CStateManager& mgr, float dt,
                                                     const CGameCamera& camera,
                                                     SCameraState& state) {
  Reset(mgr, camera, state);
}

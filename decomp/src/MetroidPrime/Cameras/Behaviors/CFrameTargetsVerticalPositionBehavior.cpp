#include "MetroidPrime/Cameras/Behaviors/CFrameTargetsVerticalPositionBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/Cameras/Behaviors/CSidescrollerTrackingBehavior.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraBuilder.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFrameTargetsData.hpp"

CFrameTargetsVerticalPositionBehavior::CFrameTargetsVerticalPositionBehavior(
    const SLdrFrameTargetsData& data)
: CCameraBehavior(NCameraData::kCBT_FrameTargetsVerticalPosition)
, mData(data)
, mTracking(nullptr) {}

CFrameTargetsVerticalPositionBehavior::~CFrameTargetsVerticalPositionBehavior() {}

void CFrameTargetsVerticalPositionBehavior::Initialize(CStateManager& mgr,
                                                       const CGameCamera& camera) {
  if (const CCameraBehavior* tracking = NCameraBuilder::get_behavior(
          camera.GetBehaviors(), NCameraData::kCBT_SidescrollerTracking)) {
    mTracking = static_cast< const CSidescrollerTrackingBehavior* >(tracking);
  }
}

void CFrameTargetsVerticalPositionBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                                  SCameraState& state) {
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  if (target == nullptr) {
    return;
  }
  float height = target->GetTargetMotion().GetGroundHeight();
  if (mTracking != nullptr && mTracking->GetMultiplayerInfo().HasOtherTargets()) {
    const CAABox& bounds = mTracking->GetMultiplayerInfo().GetBounds();
    const float t = (mData.mBias + 1.f) * 0.5f;
    CVector3f position =
        bounds.GetMinPoint() + (bounds.GetMaxPoint() - bounds.GetMinPoint()) * t;
    if (mData.mLimitOffset) {
      const float offset = CVector3f::Dot(position - target->GetTargetMotion().GetPosition(),
                                          CVector3f(0.f, 1.f, 0.f));
      const float limited = CMath::Clamp(-mData.mMaxOffset, offset, mData.mMaxOffset);
      position = position - CVector3f(0.f, 1.f, 0.f) * (offset - limited);
    }
    height = position.GetY();
  }
  state.mTransform.SetTranslation(CVector3f(state.mTransform.Get(0, 3), height,
                                            state.mTransform.Get(2, 3)));
}

void CFrameTargetsVerticalPositionBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                                      const CGameCamera& camera,
                                                      SCameraState& state) {
  Reset(mgr, camera, state);
}

void CFrameTargetsVerticalPositionBehavior::Update(CStateManager& mgr, float dt,
                                                   const CGameCamera& camera,
                                                   SCameraState& state) {
  Reset(mgr, camera, state);
}

#include "MetroidPrime/Cameras/Behaviors/CPrimaryTargetTrackingBehavior.hpp"

#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPrimaryTargetTrackingBehaviorData.hpp"

CPrimaryTargetTrackingBehavior::CPrimaryTargetTrackingBehavior(
    const SLdrPrimaryTargetTrackingBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_PrimaryTargetTracking), mData(data) {}

CPrimaryTargetTrackingBehavior::~CPrimaryTargetTrackingBehavior() {}

void CPrimaryTargetTrackingBehavior::Update(CStateManager& mgr, float dt,
                                            const CGameCamera& camera, SCameraState& state) {
  const TUniqueId last = state.mWatchedObject;
  UpdateCameraTarget(mgr, camera, state);
  if (mData.mStopOnNewTarget && last != state.mWatchedObject) {
    state.mNeedsReset = true;
  }
}

void CPrimaryTargetTrackingBehavior::UpdateCameraTarget(const CStateManager& mgr,
                                                        const CGameCamera& camera,
                                                        SCameraState& state) {
  state.mWatchedObject = kInvalidUniqueId;
  const ICameraTargetGOC* target = camera.GetFirstPrimaryCameraTarget(mgr);
  while (target != nullptr) {
    state.mWatchedObject = target->GetUniqueId();
    target = target->GetMasterCameraTargetGOC(mgr);
  }
}

void CPrimaryTargetTrackingBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                           SCameraState& state) {
  UpdateCameraTarget(mgr, camera, state);
}

void CPrimaryTargetTrackingBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                               const CGameCamera& camera, SCameraState& state) {
  Reset(mgr, camera, state);
}

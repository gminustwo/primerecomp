#pragma once

#include "MetroidPrime/Cameras/CCameraBehavior.hpp"

struct SLdrCameraTargetOrientationBehaviorData;

class CCameraTargetOrientationBehavior : public CCameraBehavior {
public:
  CCameraTargetOrientationBehavior(const SLdrCameraTargetOrientationBehaviorData& data);
  ~CCameraTargetOrientationBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  void UpdateOrientation(CStateManager& mgr, const CGameCamera& camera, SCameraState& state);

  const SLdrCameraTargetOrientationBehaviorData& mData;
  TUniqueId mTargetId; // instead of what the camera watches
};
CHECK_SIZEOF(CCameraTargetOrientationBehavior, 0x20);

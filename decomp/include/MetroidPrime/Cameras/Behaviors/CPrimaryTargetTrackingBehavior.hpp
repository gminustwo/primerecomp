#pragma once

#include "MetroidPrime/Cameras/CCameraBehavior.hpp"

struct SLdrPrimaryTargetTrackingBehaviorData;

class CPrimaryTargetTrackingBehavior : public CCameraBehavior {
public:
  CPrimaryTargetTrackingBehavior(const SLdrPrimaryTargetTrackingBehaviorData& data);
  ~CPrimaryTargetTrackingBehavior() override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;

private:
  void UpdateCameraTarget(const CStateManager& mgr, const CGameCamera& camera, SCameraState& state);

  const SLdrPrimaryTargetTrackingBehaviorData& mData;
};
CHECK_SIZEOF(CPrimaryTargetTrackingBehavior, 0x18);

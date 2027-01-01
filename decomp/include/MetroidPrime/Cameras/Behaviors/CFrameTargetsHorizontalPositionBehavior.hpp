#pragma once

#include "MetroidPrime/Cameras/CCameraBehavior.hpp"

class CSidescrollerTrackingBehavior;
struct SLdrFrameTargetsData;

class CFrameTargetsHorizontalPositionBehavior : public CCameraBehavior {
public:
  CFrameTargetsHorizontalPositionBehavior(const SLdrFrameTargetsData& data);
  ~CFrameTargetsHorizontalPositionBehavior() override;
  void Initialize(CStateManager& mgr, const CGameCamera& camera) override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  const SLdrFrameTargetsData& mData;
  const CSidescrollerTrackingBehavior* mTracking;
};
CHECK_SIZEOF(CFrameTargetsHorizontalPositionBehavior, 0x20);

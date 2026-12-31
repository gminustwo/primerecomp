#pragma once

#include "MetroidPrime/Cameras/CCameraBehavior.hpp"

struct SLdrOffsetPositionBehaviorData;

class COffsetPositionBehavior : public CCameraBehavior {
public:
  COffsetPositionBehavior(const SLdrOffsetPositionBehaviorData& data);
  ~COffsetPositionBehavior() override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;

private:
  const SLdrOffsetPositionBehaviorData& mData;
};
CHECK_SIZEOF(COffsetPositionBehavior, 0x18);

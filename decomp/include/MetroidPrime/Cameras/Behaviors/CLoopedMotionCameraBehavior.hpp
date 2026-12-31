#pragma once

#include "MetroidPrime/Cameras/CCameraBehavior.hpp"

struct SLdrLoopedMotionBehaviorData;

class CLoopedMotionCameraBehavior : public CCameraBehavior {
public:
  CLoopedMotionCameraBehavior(const SLdrLoopedMotionBehaviorData& data);
  ~CLoopedMotionCameraBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  const SLdrLoopedMotionBehaviorData& mData;
  float mTime;
};
CHECK_SIZEOF(CLoopedMotionCameraBehavior, 0x20);

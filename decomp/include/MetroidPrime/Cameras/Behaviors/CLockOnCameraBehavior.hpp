#pragma once

#include "MetroidPrime/Cameras/CCameraBehavior.hpp"

struct SLdrLockOnCameraBehaviorData;

class CLockOnCameraBehavior : public CCameraBehavior {
public:
  CLockOnCameraBehavior(const SLdrLockOnCameraBehaviorData& data);
  ~CLockOnCameraBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  void SetDesiredTransform(CStateManager& mgr, const CGameCamera& camera, SCameraState& state);

  const SLdrLockOnCameraBehaviorData& mData;
};
CHECK_SIZEOF(CLockOnCameraBehavior, 0x18);

#pragma once

#include "MetroidPrime/Cameras/CCameraBehavior.hpp"

struct SLdrSpinCameraBehaviorData;

class CSpinBehavior : public CCameraBehavior {
public:
  CSpinBehavior(const SLdrSpinCameraBehaviorData& data);
  ~CSpinBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  const SLdrSpinCameraBehaviorData& mData;
};
CHECK_SIZEOF(CSpinBehavior, 0x18);

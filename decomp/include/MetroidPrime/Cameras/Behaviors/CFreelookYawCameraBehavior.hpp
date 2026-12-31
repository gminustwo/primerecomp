#pragma once

#include "Kyoto/Math/CConvergence.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "rstl/single_ptr.hpp"

struct SLdrFreelookYawBehaviorData;

class CFreelookYawCameraBehavior : public CCameraBehavior {
public:
  CFreelookYawCameraBehavior(const SLdrFreelookYawBehaviorData& data);
  ~CFreelookYawCameraBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  const SLdrFreelookYawBehaviorData& mData;
  rstl::single_ptr< CConvergence > mConvergence;
};
CHECK_SIZEOF(CFreelookYawCameraBehavior, 0x20);

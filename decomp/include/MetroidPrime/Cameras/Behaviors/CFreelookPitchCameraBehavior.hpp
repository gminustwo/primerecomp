#pragma once

#include "Kyoto/Math/CConvergence.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "rstl/single_ptr.hpp"

struct SLdrFreelookPitchBehaviorData;

class CFreelookPitchCameraBehavior : public CCameraBehavior {
public:
  CFreelookPitchCameraBehavior(const SLdrFreelookPitchBehaviorData& data);
  ~CFreelookPitchCameraBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  const SLdrFreelookPitchBehaviorData& mData;
  rstl::single_ptr< CConvergence > mConvergence;
  float mPitch; // in degrees
};
CHECK_SIZEOF(CFreelookPitchCameraBehavior, 0x28);

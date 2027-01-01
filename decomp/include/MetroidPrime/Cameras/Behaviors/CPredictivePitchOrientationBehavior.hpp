#pragma once

#include "Kyoto/Math/CConvergence.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "rstl/auto_ptr.hpp"

struct SLdrPredictivePitchOrientationBehaviorData;

class CPredictivePitchOrientationBehavior : public CCameraBehavior {
public:
  CPredictivePitchOrientationBehavior(const SLdrPredictivePitchOrientationBehaviorData& data);
  ~CPredictivePitchOrientationBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  CRelAngle GetDesiredPitch(const CStateManager& mgr, const CGameCamera& camera,
                            const SCameraState& state) const;
  void UpdateOrientation(SCameraState& state);

  const SLdrPredictivePitchOrientationBehaviorData& mData;
  rstl::auto_ptr< CConvergence > mRate;
  rstl::auto_ptr< CConvergence > mPitch; // in degrees
};
CHECK_SIZEOF(CPredictivePitchOrientationBehavior, 0x38);

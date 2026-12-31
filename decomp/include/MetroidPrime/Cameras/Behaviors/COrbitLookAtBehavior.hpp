#pragma once

#include "Kyoto/Math/CConvergence.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "rstl/single_ptr.hpp"

struct SLdrOrbitLookAtBehaviorData;

class COrbitLookAtBehavior : public CCameraBehavior {
public:
  COrbitLookAtBehavior(const SLdrOrbitLookAtBehaviorData& data);
  ~COrbitLookAtBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;
  void ProcessInput(CStateManager& mgr, const CFinalInput& input, const CGameCamera& camera) override;

private:
  const SLdrOrbitLookAtBehaviorData& mData;
  float mTurnSpeed; // in degrees
  bool mSkip;
  rstl::single_ptr< CConvergence > mDistance;
  rstl::single_ptr< CConvergence > mHeight;
};
CHECK_SIZEOF(COrbitLookAtBehavior, 0x30);

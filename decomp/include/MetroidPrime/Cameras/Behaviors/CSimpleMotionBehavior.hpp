#pragma once

#include "Kyoto/Math/CConvergence.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "rstl/single_ptr.hpp"

struct SLdrSimpleMotionBehaviorData;

class CSimpleMotionBehavior : public CCameraBehavior {
public:
  CSimpleMotionBehavior(const SLdrSimpleMotionBehaviorData& data);
  ~CSimpleMotionBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  float UpdateVerticalMotionFactor(const CStateManager& mgr, float dt, TUniqueId target,
                                   float height);

  const SLdrSimpleMotionBehaviorData& mData;
  rstl::single_ptr< CConvergence > mMotion;
  rstl::single_ptr< CConvergence > mVertical; // null when up and down is no different
  rstl::single_ptr< CConvergence > mVerticalFactor;
};
CHECK_SIZEOF(CSimpleMotionBehavior, 0x30);

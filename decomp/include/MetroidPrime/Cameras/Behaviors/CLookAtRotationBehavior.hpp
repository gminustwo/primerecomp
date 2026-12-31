#pragma once

#include "Kyoto/Math/CConvergence.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "rstl/single_ptr.hpp"

struct SLdrLookAtRotationBehaviorData;

class CLookAtRotationBehavior : public CCameraBehavior {
public:
  CLookAtRotationBehavior(const SLdrLookAtRotationBehaviorData& data);
  ~CLookAtRotationBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  const SLdrLookAtRotationBehaviorData& mData;
  rstl::single_ptr< CConvergence > mConvergence;
};
CHECK_SIZEOF(CLookAtRotationBehavior, 0x20);

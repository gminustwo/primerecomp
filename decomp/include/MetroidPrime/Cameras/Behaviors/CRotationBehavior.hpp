#pragma once

#include "Kyoto/Math/CConvergence.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "rstl/single_ptr.hpp"

struct SLdrRotationBehaviorData;

class CRotationBehavior : public CCameraBehavior {
public:
  CRotationBehavior(const SLdrRotationBehaviorData& data);
  ~CRotationBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  const SLdrRotationBehaviorData& mData;
  rstl::single_ptr< CConvergence > mConvergence;
};
CHECK_SIZEOF(CRotationBehavior, 0x20);

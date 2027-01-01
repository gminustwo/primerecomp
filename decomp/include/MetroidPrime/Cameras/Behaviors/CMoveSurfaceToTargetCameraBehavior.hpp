#pragma once

#include "Kyoto/Math/CConvergence.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "rstl/single_ptr.hpp"

struct SLdrMoveSurfaceToTargetBehaviorData;

class CMoveSurfaceToTargetCameraBehavior : public CCameraBehavior {
public:
  CMoveSurfaceToTargetCameraBehavior(const SLdrMoveSurfaceToTargetBehaviorData& data);
  ~CMoveSurfaceToTargetCameraBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  CTransform4f GetDesiredSurfaceTransform(CStateManager& mgr, const CTransform4f& current,
                                          const SCameraState& state) const;

  const SLdrMoveSurfaceToTargetBehaviorData& mData;
  rstl::single_ptr< CConvergence > mMove; // null when it does not move
  rstl::single_ptr< CConvergence > mTurn;
};
CHECK_SIZEOF(CMoveSurfaceToTargetCameraBehavior, 0x28);

#pragma once

#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "MetroidPrime/Cameras/NCameraBuilder.hpp"

class CVector3f;
struct SLdrRestrictPositionCameraBehaviorData;

class CRestrictPositionCameraBehavior : public CCameraBehavior {
public:
  CRestrictPositionCameraBehavior(const SLdrRestrictPositionCameraBehaviorData& data);
  ~CRestrictPositionCameraBehavior() override;
  void Initialize(CStateManager& mgr, const CGameCamera& camera) override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;
  void ProcessInput(CStateManager& mgr, const CFinalInput& input, const CGameCamera& camera) override;

private:
  void RestrictMovement(const CVector3f& from, SCameraState& state);

  const SLdrRestrictPositionCameraBehaviorData& mData;
  TBehaviors mBehaviors;
};
CHECK_SIZEOF(CRestrictPositionCameraBehavior, 0x28);

#pragma once

#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "MetroidPrime/Cameras/NCameraBuilder.hpp"

class CVector3f;
struct SLdrRestrictLookAtBehaviorData;

class CRestrictLookAtCameraBehavior : public CCameraBehavior {
public:
  CRestrictLookAtCameraBehavior(const SLdrRestrictLookAtBehaviorData& data);
  ~CRestrictLookAtCameraBehavior() override;
  void Initialize(CStateManager& mgr, const CGameCamera& camera) override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;
  void ProcessInput(CStateManager& mgr, const CFinalInput& input, const CGameCamera& camera) override;

private:
  void RestrictLookAt(const CVector3f& from, SCameraState& state);

  const SLdrRestrictLookAtBehaviorData& mData;
  TBehaviors mBehaviors;
};
CHECK_SIZEOF(CRestrictLookAtCameraBehavior, 0x28);

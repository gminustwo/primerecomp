#pragma once

#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CConvergence.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "MetroidPrime/Cameras/NCameraBuilder.hpp"
#include "rstl/single_ptr.hpp"

struct SLdrFreelookOverrideBehaviorData;

class CFreelookOverrideCameraBehavior : public CCameraBehavior {
public:
  CFreelookOverrideCameraBehavior(const SLdrFreelookOverrideBehaviorData& data);
  ~CFreelookOverrideCameraBehavior() override;
  void Initialize(CStateManager& mgr, const CGameCamera& camera) override;
  void ProcessInput(CStateManager& mgr, const CFinalInput& input, const CGameCamera& camera) override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;
  void Cleanup(CStateManager& mgr, const CGameCamera& camera) override;

private:
  void SetFreelookState(NCameraData::EFreelookState state);
  void UpdateRecentering(float dt, SCameraState& state);

  const SLdrFreelookOverrideBehaviorData& mData;
  TBehaviors mBehaviors;
  TBehaviors mFreelookBehaviors;
  NCameraData::EFreelookState mState;
  rstl::single_ptr< CConvergence > mRecentering; // how far it still has to turn, in degrees
  CAbsAngle mTargetYaw;
  bool mStateChanged;
  float mIdleTime;
};
CHECK_SIZEOF(CFreelookOverrideCameraBehavior, 0x58);

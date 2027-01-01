#pragma once

#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CConvergence.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "rstl/auto_ptr.hpp"

class CDetectTargetInCombatCameraBehavior;
class CTargetWhiskersCameraBehavior;
struct SLdrPredictiveYawOrientationBehaviorData;

class CPredictiveYawOrientationBehavior : public CCameraBehavior {
public:
  CPredictiveYawOrientationBehavior(const SLdrPredictiveYawOrientationBehaviorData& data);
  ~CPredictiveYawOrientationBehavior() override;
  void Initialize(CStateManager& mgr, const CGameCamera& camera) override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  void UpdateOrientation(SCameraState& state);

  const SLdrPredictiveYawOrientationBehaviorData& mData;
  rstl::auto_ptr< CConvergence > mYaw; // in degrees, off the heading
  rstl::auto_ptr< CConvergence > mRate;
  const CDetectTargetInCombatCameraBehavior* mCombat;
  const CTargetWhiskersCameraBehavior* mWhiskers;
  CAbsAngle mHeading;
  float mWhiskerTime;
  bool mAtRest;
};
CHECK_SIZEOF(CPredictiveYawOrientationBehavior, 0x58);

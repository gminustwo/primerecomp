#pragma once

#include "Kyoto/Math/CConvergence.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "rstl/single_ptr.hpp"

class CVector3f;
class ICameraTargetGOC;
struct SLdrChaseBehaviorData;

class CChaseCameraBehavior : public CCameraBehavior {
public:
  CChaseCameraBehavior(const SLdrChaseBehaviorData& data);
  ~CChaseCameraBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;
  void ProcessInput(CStateManager& mgr, const CFinalInput& input, const CGameCamera& camera) override;

private:
  bool RecenteredByInput(CStateManager& mgr, const CGameCamera& camera) const;
  CVector3f FindDesiredPosition(const CStateManager& mgr, const CGameCamera& camera,
                                const ICameraTargetGOC& target, const SCameraState& state,
                                float distance, float height, const CVector3f& heading) const;
  void UpdateHeading(const CVector3f& from, const CVector3f& to, const ICameraTargetGOC& target,
                     float dt, CVector3f& heading, NCameraTarget::EIncludePlatformMotion platform);
  void UpdatePositionForLineOfSight(const ICameraTargetGOC& target, const CVector3f& from,
                                    const CVector3f& to, SCameraState& state);

  const SLdrChaseBehaviorData& mData;
  float mRunTime; // since the target began to go another way than the camera looks
  rstl::single_ptr< CConvergence > mHeadingConvergence;
  rstl::single_ptr< CConvergence > mDesiredDistance;
  rstl::single_ptr< CConvergence > mDistance;
  rstl::single_ptr< CConvergence > mHeight;
  CVector3f mLastLookAtPosition; // the target's
  CVector3f mHeading;
  bool mRecenter;
  bool mHasCombatOffset;
};
CHECK_SIZEOF(CChaseCameraBehavior, 0x60);

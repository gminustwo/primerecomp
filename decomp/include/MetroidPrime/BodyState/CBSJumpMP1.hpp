#pragma once

#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "types.h"

class CBSJumpMP1 : public CBodyStateMP1 {
public:
  CBSJumpMP1();
  ~CBSJumpMP1() override = default;
  bool IsInAir(const CBodyControllerMP1& bc) const override;
  bool IsMoving() const override { return true; }
  bool ApplyHeadTracking() const override { return false; }
  bool ApplyAnimationDeltas() const override;
  bool CanShoot() const override;
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;

  void TakeOff(CStateManager& mgr, CBodyControllerMP1& bc);
  pas::EAnimationState GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const;
  bool CheckForWallBounce(CBodyControllerMP1& bc, CStateManager& mgr);
  void CheckForLand(CBodyControllerMP1& bc, CStateManager& mgr);

private:
  pas::EJumpState mState;
  pas::EJumpType mJumpType;
  CVector3f mWaypoint1;
  CVector3f mVelocity;
  CVector3f mWaypoint2;
  bool mApplyLaunchVel : 1;
  bool mWallJump : 1;
  bool mWallBounceRight : 1;
  bool mHasWallBounced : 1;
  bool mStartInJumpLoop : 1;
  bool mFaceTarget : 1;

};
CHECK_SIZEOF(CBSJumpMP1, 0x38);

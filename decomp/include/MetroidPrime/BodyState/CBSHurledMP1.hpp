#pragma once

#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "types.h"

class CBSHurledMP1 : public CBodyStateMP1 {
public:
  CBSHurledMP1();
  ~CBSHurledMP1() override = default;
  bool IsInAir(const CBodyControllerMP1& bc) const override;
  bool IsMoving() const override { return true; }
  bool ApplyHeadTracking() const override { return false; }
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;

  pas::EAnimationState GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const;
  bool ShouldStartLand(CBodyControllerMP1& bc, float dt, CStateManager& mgr);
  void PlayLandAnimation(CBodyControllerMP1& bc, CStateManager& mgr);
  bool ShouldStartStrikeWall(CBodyControllerMP1& bc) const;
  void PlayStrikeWallAnimation(CBodyControllerMP1& bc, CStateManager& mgr);
  void Recover(CStateManager& mgr, CBodyControllerMP1& bc, pas::EHurledState state);

private:
  pas::EHurledState mState;
  float mKnockAngle;
  int mAnimSeries;
  float mRotateSpeed;
  float mRemTime;
  float mCurTime;
  mutable CVector3f mLastTranslation;
  mutable float mLandedDur;
  bool mNeedsRecover : 1;

};
CHECK_SIZEOF(CBSHurledMP1, 0x38);

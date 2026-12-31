#pragma once

#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "types.h"

class CBSKnockBackMP1 : public CBodyStateMP1 {
public:
  CBSKnockBackMP1();
  ~CBSKnockBackMP1() override = default;
  bool IsMoving() const override { return true; }
  bool GetAllowTransitionToLocomotion() const override { return mAllowTransitionToLocomotion; }
  void SetAllowTransitionToLocomotion(bool allow) override { mAllowTransitionToLocomotion = allow; }
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;

  pas::EAnimationState GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const;

private:
  float mCurTime;
  float mRotateSpeed;
  float mRemTime;

  bool mAllowTransitionToLocomotion;
};
CHECK_SIZEOF(CBSKnockBackMP1, 0x18);

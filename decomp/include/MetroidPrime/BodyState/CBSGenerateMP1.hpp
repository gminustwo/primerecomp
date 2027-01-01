#pragma once

#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "types.h"

class CBSGenerateMP1 : public CBodyStateMP1 {
public:
  CBSGenerateMP1();
  ~CBSGenerateMP1() override = default;
  bool GetAllowTransitionToLocomotion() const override { return mAllowTransitionToLocomotion; }
  void SetAllowTransitionToLocomotion(bool allow) override { mAllowTransitionToLocomotion = allow; }
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;

  pas::EAnimationState GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const;

private:
  bool mAllowKnockBack; // while it lasts
  bool mAllowTransitionToLocomotion;
};
CHECK_SIZEOF(CBSGenerateMP1, 0x10);

#pragma once

#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "types.h"

class CBSProjectileAttackMP1 : public CBodyStateMP1 {
public:
  CBSProjectileAttackMP1();
  ~CBSProjectileAttackMP1() override = default;
  bool CanShoot() const override;
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;

  bool CanUseGrids() const;
  pas::EAnimationState GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const;

private:
  // The animation for all directions, and its parameter, which is the angle.
  int mGridAnim;
  int mGridParameter;
};
CHECK_SIZEOF(CBSProjectileAttackMP1, 0x10);

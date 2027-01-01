#pragma once

#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "types.h"

class CBSDieMP1 : public CBodyStateMP1 {
public:
  CBSDieMP1();
  ~CBSDieMP1() override = default;
  bool IsDead() const override { return mIsDead; }
  bool IsDying() const override { return true; }
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;

private:
  float mRemTime;
  bool mIsDead;

};
CHECK_SIZEOF(CBSDieMP1, 0x10);

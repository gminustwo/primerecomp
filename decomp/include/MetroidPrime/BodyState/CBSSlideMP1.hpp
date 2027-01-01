#pragma once

#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "types.h"

class CBSSlideMP1 : public CBodyStateMP1 {
public:
  CBSSlideMP1();
  ~CBSSlideMP1() override = default;
  bool IsMoving() const override { return true; }
  bool ApplyHeadTracking() const override { return false; }
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;

  pas::EAnimationState GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const;

private:
  float mRotateSpeed;

};
CHECK_SIZEOF(CBSSlideMP1, 0x10);

#pragma once

#include "Kyoto/Animation/CPASDatabase.hpp"
#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "types.h"

class CBSGroundHitMP1 : public CBodyStateMP1 {
public:
  CBSGroundHitMP1();
  ~CBSGroundHitMP1() override = default;
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;

  pas::EAnimationState GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const;

private:
  float mRotateSpeed;
  float mRemTime;
  pas::EFallState mFallState;

};
CHECK_SIZEOF(CBSGroundHitMP1, 0x18);

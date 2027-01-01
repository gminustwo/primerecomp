#pragma once

#include "Kyoto/Animation/CPASDatabase.hpp"
#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "types.h"

class CBSGetupMP1 : public CBodyStateMP1 {
public:
  CBSGetupMP1();
  ~CBSGetupMP1() override = default;
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;

  pas::EAnimationState GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const;

private:
  pas::EFallState mFallState;

};
CHECK_SIZEOF(CBSGetupMP1, 0x10);

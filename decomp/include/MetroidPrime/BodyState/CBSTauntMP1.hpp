#pragma once

#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "types.h"

class CBSTauntMP1 : public CBodyStateMP1 {
public:
  CBSTauntMP1();
  ~CBSTauntMP1() override = default;
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;

  pas::EAnimationState GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const;

};
CHECK_SIZEOF(CBSTauntMP1, 0x8);

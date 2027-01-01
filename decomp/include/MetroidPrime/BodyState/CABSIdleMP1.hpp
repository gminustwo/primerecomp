#pragma once

#include "MetroidPrime/BodyState/CAdditiveBodyStateMP1.hpp"
#include "types.h"

class CABSIdleMP1 : public CAdditiveBodyStateMP1 {
public:
  ~CABSIdleMP1() override = default;
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;
  int GetCurrentAnimId() const override { return -1; }

  pas::EAnimationState GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const;

};
CHECK_SIZEOF(CABSIdleMP1, 0x8);

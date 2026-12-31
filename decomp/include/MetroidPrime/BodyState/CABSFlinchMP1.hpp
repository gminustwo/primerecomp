#pragma once

#include "MetroidPrime/BodyState/CAdditiveBodyStateMP1.hpp"
#include "types.h"

class CABSFlinchMP1 : public CAdditiveBodyStateMP1 {
public:
  CABSFlinchMP1();
  ~CABSFlinchMP1() override = default;
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;
  int GetCurrentAnimId() const override { return mAnim; }

  pas::EAnimationState GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const;

  float mWeight;
  uint mAnim;

};
CHECK_SIZEOF(CABSFlinchMP1, 0x10);

#pragma once

#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "types.h"

class CActorMP1;

class CBSLieOnGroundMP1 : public CBodyStateMP1 {
public:
  CBSLieOnGroundMP1(const CActorMP1& actor);
  ~CBSLieOnGroundMP1() override = default;
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;

  pas::EAnimationState GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const;

private:
  uint mHasGroundHit : 1;

};
CHECK_SIZEOF(CBSLieOnGroundMP1, 0x10);

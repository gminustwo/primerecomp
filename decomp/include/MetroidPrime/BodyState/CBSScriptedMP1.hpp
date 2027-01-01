#pragma once

#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "types.h"

class CBSScriptedMP1 : public CBodyStateMP1 {
public:
  CBSScriptedMP1();
  ~CBSScriptedMP1() override = default;
  bool ApplyHeadTracking() const override { return false; }
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;

  pas::EAnimationState GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const;

private:
  bool mLoopAnim : 1;
  bool mTimedLoop : 1;
  float mRemTime;

};
CHECK_SIZEOF(CBSScriptedMP1, 0x10);

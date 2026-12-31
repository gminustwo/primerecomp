#pragma once

#include "Kyoto/Animation/CPASDatabase.hpp"
#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "types.h"

class CBSLoopReactionMP1 : public CBodyStateMP1 {
public:
  CBSLoopReactionMP1();
  ~CBSLoopReactionMP1() override = default;
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;

  pas::EAnimationState GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const;
  bool PlayExitAnimation(CBodyControllerMP1& bc, CStateManager& mgr) const;

private:
  pas::ELoopState mState;
  pas::EReactionType mReactionType;
  bool mLoopHit : 1;

};
CHECK_SIZEOF(CBSLoopReactionMP1, 0x18);

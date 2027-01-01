#pragma once

#include "Kyoto/Animation/CPASDatabase.hpp"
#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "types.h"

class CBSLoopAttackMP1 : public CBodyStateMP1 {
public:
  CBSLoopAttackMP1();
  ~CBSLoopAttackMP1() override = default;
  bool CanShoot() const override;
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;

  pas::EAnimationState GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const;

public:
  pas::ELoopState GetState() const { return mState; }
  pas::ELoopAttackType GetAttackType() const { return mLoopAttackType; }
  bool GetAdvance() const { return mAdvance; }

private:
  pas::ELoopState mState;
  pas::ELoopAttackType mLoopAttackType;
  bool mWaitForAnimOver : 1;
  bool mAdvance : 1;

};
CHECK_SIZEOF(CBSLoopAttackMP1, 0x18);

#pragma once

#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/BodyState/CBodyStateCmdMgrMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "types.h"

class CBSAttackMP1 : public CBodyStateMP1 {
public:
  CBSAttackMP1();
  ~CBSAttackMP1() override;
  bool CanShoot() const override;
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;

  pas::EAnimationState GetBodyStateTransition(float dt, CBodyControllerMP1& bc);
  void AlignTargetPosition(float dt, CBodyControllerMP1& bc, CStateManager& mgr) const;

private:
  pas::EAnimationState mNextState;
  CBCSlideCmdMP1 mSlide;
  CVector3f mTargetPos;
  float mAlignTargetPosStartTime;
  float mAlignTargetPosTime;
  float mCurTime;

};
CHECK_SIZEOF(CBSAttackMP1, 0x48);

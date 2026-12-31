#pragma once

#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "types.h"

class CVector3f;

class CBSTurnMP1 : public CBodyStateMP1 {
public:
  CBSTurnMP1();
  ~CBSTurnMP1() override = default;
  bool CanShoot() const override { return true; }
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;
  virtual pas::EAnimationState GetBodyStateTransition(float dt, CBodyControllerMP1& bc);

  float GetTurnAngle(const CBodyControllerMP1& bc, const CVector3f& dir) const;
  bool FacingDest(CBodyControllerMP1& bc) const;

protected:
  float mRotateSpeed;
  CVector2f mDest;
  pas::ETurnDirection mTurnDir;

};
CHECK_SIZEOF(CBSTurnMP1, 0x18);

class CBSFlyerTurnMP1 : public CBSTurnMP1 {
public:
  CBSFlyerTurnMP1();
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
};
CHECK_SIZEOF(CBSFlyerTurnMP1, 0x18);

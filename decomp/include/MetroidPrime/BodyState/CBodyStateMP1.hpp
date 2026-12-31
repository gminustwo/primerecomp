#pragma once

#include "Kyoto/Animation/CharacterCommon.hpp"
#include "types.h"

class CBodyControllerMP1;
class CStateManager;

// What a creature's whole body does. It stays in it until UpdateBody returns another.
class CBodyStateMP1 {
public:
  virtual ~CBodyStateMP1() {}
  virtual bool IsInAir(const CBodyControllerMP1& bc) const { return false; }
  virtual bool IsDead() const { return false; }
  virtual bool IsDying() const { return false; }
  virtual bool IsMoving() const { return false; }
  virtual bool ApplyGravity() const { return true; }
  virtual bool ApplyHeadTracking() const { return true; }
  virtual bool ApplyAnimationDeltas() const { return true; }
  virtual bool CanShoot() const { return false; }
  virtual pas::ELocomotionAnim LookupLocomotionAnim() const { return pas::kLA_Invalid; }
  virtual bool GetAllowTransitionToLocomotion() const { return true; }
  virtual void SetAllowTransitionToLocomotion(bool allow) {}
  virtual void Start(CBodyControllerMP1& bc, CStateManager& mgr) = 0;
  virtual pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc,
                                          CStateManager& mgr) = 0;
  virtual void Shutdown(CBodyControllerMP1& bc) = 0;
};
CHECK_SIZEOF(CBodyStateMP1, 0x8);

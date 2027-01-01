#pragma once

#include "Kyoto/Animation/CharacterCommon.hpp"
#include "types.h"

class CBodyControllerMP1;
class CStateManager;

// What a creature does on top of its body state: aim, flinch or react.
class CAdditiveBodyStateMP1 {
public:
  virtual ~CAdditiveBodyStateMP1() {}
  virtual bool ApplyHeadTracking() const { return true; }
  virtual bool CanShoot() const { return true; }
  virtual void Start(CBodyControllerMP1& bc, CStateManager& mgr) = 0;
  virtual pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc,
                                          CStateManager& mgr) = 0;
  virtual void Shutdown(CBodyControllerMP1& bc) = 0;
  virtual int GetCurrentAnimId() const = 0;
};
CHECK_SIZEOF(CAdditiveBodyStateMP1, 0x8);

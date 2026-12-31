#pragma once

#include "types.h"

// What shows that Samus looks around freely.
class IHudFreeLookInterfaceMP1 {
public:
  virtual ~IHudFreeLookInterfaceMP1() {}
  virtual void SetFreeLookState(bool freeLook, bool controlHeld, bool lockedOn, float angle) = 0;
  virtual void SetIsVisibleDebug(bool visible) = 0;
  virtual void SetIsVisibleGame(bool visible) = 0;
  virtual void Update(float dt) = 0;
};

#pragma once

#include "types.h"

// Turns a button that is held into presses.
class CGuiAutoRepeatData {
public:
  CGuiAutoRepeatData();

  // Whether it counts as pressed now.
  bool Update(float dt, bool pressed);

private:
  float mTimer;
};

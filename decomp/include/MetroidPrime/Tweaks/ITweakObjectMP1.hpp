#pragma once

#include "types.h"

class ITweakObjectMP1 {
public:
  virtual ~ITweakObjectMP1() {}
};

// The structures have a number that is 0 by default as a uint. These are floats, as in the GameCube game's tweaks.
inline float Real(uint bits) { return __builtin_bit_cast(float, bits); }

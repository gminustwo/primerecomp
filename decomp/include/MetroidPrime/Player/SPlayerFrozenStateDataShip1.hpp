#pragma once

#include "Kyoto/CObjectId.hpp"
#include "types.h"

// What freezing the player shows and plays. The fields' names are guesses from their use.
struct SPlayerFrozenStateDataShip1 {
  SPlayerFrozenStateDataShip1();
  SPlayerFrozenStateDataShip1(const CObjectId& a, const CObjectId& b, const CObjectId& c,
                              const CObjectId& d);

  CObjectId x0_;
  CObjectId x10_;
  CObjectId x20_;
  CObjectId x30_;
};
CHECK_SIZEOF(SPlayerFrozenStateDataShip1, 0x40);

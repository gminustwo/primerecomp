#pragma once

#include "Kyoto/Math/CFilteredRandomRange.hpp"
#include "types.h"

class CRandom16;

// Numbers from 0 to 1, without those that don't look random after the ones before. The names of the fields are guesses.
class CFilteredRandomReal {
public:
  CFilteredRandomReal();

  float Next(CRandom16& rand);

private:
  bool LooksRandom() const; // always inlined

  float mValues[5];            // the last one is the newest
  CFilteredRandomRange mRange; // the first digit after the point
};
CHECK_SIZEOF(CFilteredRandomReal, 0x58);

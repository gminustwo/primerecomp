#pragma once

#include "types.h"

class CRandom16;

// Random numbers from -1 to 1 around 0, without those that don't look random after the ones before.
class CFilteredRandomGaussian {
public:
  CFilteredRandomGaussian();

  float Next(CRandom16& rand);

private:
  bool LooksRandom() const;

  float mSpare; // they are made in pairs; 100 when there is none
  float mValues[5]; // the last one is the newest
};
CHECK_SIZEOF(CFilteredRandomGaussian, 0x18);

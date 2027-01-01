#pragma once

#include "rstl/bitset.hpp"
#include "types.h"

// How loud the sounds of some buses are together, for those who asked. The names of the fields are guesses.
class CSoundLevelListener {
public:
  bool Register(uint id, const rstl::bitset< 255 >& buses); // false when there is no room
  void Unregister(uint id);
  float QueryLevel(uint id) const;
  void ResetLevels();
  void UpdateLevel(uchar busId, float level);

private:
  static const uint kMaxListeners = 32;

  uint mCount;
  uint mIds[kMaxListeners];
  float mLevels[kMaxListeners];
  rstl::bitset< 255 > mBuses[kMaxListeners];
};
CHECK_SIZEOF(CSoundLevelListener, 0x504);

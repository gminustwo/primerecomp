#include "Kyoto/Audio/CSoundLevelListener.hpp"

extern "C" void* memset(void* to, int value, size_t size);

bool CSoundLevelListener::Register(uint id, const rstl::bitset< 255 >& buses) {
  if (mCount >= kMaxListeners) {
    return false;
  }
  mIds[mCount] = id;
  mBuses[mCount] = buses;
  ++mCount;
  return true;
}

void CSoundLevelListener::Unregister(uint id) {
  for (uint i = 0; i < mCount;) {
    if (mIds[i] != id) {
      ++i;
      continue;
    }
    const uint last = mCount - 1;
    if (i != last) {
      mIds[i] = mIds[last];
      mLevels[i] = mLevels[last];
      mBuses[i] = mBuses[last];
    }
    mCount = last;
  }
}

float CSoundLevelListener::QueryLevel(uint id) const {
  float level = 0.f;
  for (uint i = 0; i < mCount; ++i) {
    if (mIds[i] == id) {
      level += mLevels[i];
    }
  }
  return level;
}

void CSoundLevelListener::ResetLevels() { memset(mLevels, 0, mCount * sizeof(float)); }

void CSoundLevelListener::UpdateLevel(uchar busId, float level) {
  if (!(level > 0.f)) {
    return;
  }
  for (uint i = 0; i < mCount; ++i) {
    if (mBuses[i].test(busId)) {
      mLevels[i] += level;
    }
  }
}

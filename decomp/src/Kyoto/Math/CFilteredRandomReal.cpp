#include "Kyoto/Math/CFilteredRandomReal.hpp"

#include "Kyoto/CRandom16.hpp"

CFilteredRandomReal::CFilteredRandomReal() : mValues{0.9f, 0.3f, 0.1f, 0.4f, 0.6f} { mRange.SetMaxRunLength(2); }

static inline bool IsWithin(float difference, float limit) { return difference >= -limit && difference <= limit; }

inline bool CFilteredRandomReal::LooksRandom() const {
  const float* const v = mValues;
  if (IsWithin(v[3] - v[2], 0.1f) && IsWithin(v[4] - v[2], 0.1f) && IsWithin(v[4] - v[3], 0.1f)) {
    return false;
  }
  if (IsWithin(v[4] - v[3], 0.02f)) {
    return false;
  }
  if (v[3] > v[2] && v[4] > v[3] && v[2] > v[1] && v[1] > v[0]) {
    return false;
  }
  if (v[3] < v[2] && v[4] < v[3] && v[2] < v[1] && v[1] < v[0]) {
    return false;
  }
  return true;
}

float CFilteredRandomReal::Next(CRandom16& rand) {
  for (int i = 0; i < 4; ++i) {
    mValues[i] = mValues[i + 1];
  }
  for (int i = 0; i < 50; ++i) {
    const float digit = float(mRange.Next(rand, 10));
    const float value = (rand.Float() + digit) * 0.1f;
    mValues[4] = value < 1.f ? value : 1.f;
    if (LooksRandom()) {
      break;
    }
  }
  return mValues[4];
}

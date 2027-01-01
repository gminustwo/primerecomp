#include "Kyoto/Math/CFilteredRandomGaussian.hpp"

#include "Kyoto/CRandom16.hpp"

extern "C" float log10f(float);

static const float kNoSpare = 100.f;

CFilteredRandomGaussian::CFilteredRandomGaussian()
: mSpare(kNoSpare), mValues{0.9f, 0.3f, 0.6f, 0.4f, 0.8f} {}

static inline bool IsWithin(float difference, float limit) { return difference >= -limit && difference <= limit; }

inline bool CFilteredRandomGaussian::LooksRandom() const {
  const float* const v = mValues;
  if (v[4] < 0.f && v[3] < 0.f && v[2] < 0.f && v[1] < 0.f) {
    return false;
  }
  if (v[4] > 0.f && v[3] > 0.f && v[2] > 0.f && v[1] > 0.f) {
    return false;
  }
  if (IsWithin(v[3] - v[2], 0.1f) && IsWithin(v[4] - v[2], 0.1f) && IsWithin(v[4] - v[3], 0.1f)) {
    return false;
  }
  if (IsWithin(v[4] - v[3], 0.02f)) {
    return false;
  }
  if (v[4] > v[3] && v[3] > v[2] && v[2] > v[1] && v[1] > v[0]) {
    return false;
  }
  if (v[4] < v[3] && v[3] < v[2] && v[2] < v[1] && v[1] < v[0]) {
    return false;
  }
  return true;
}

float CFilteredRandomGaussian::Next(CRandom16& rand) {
  mValues[0] = mValues[1];
  mValues[1] = mValues[2];
  mValues[2] = mValues[3];
  mValues[3] = mValues[4];
  do {
    if (mSpare == kNoSpare) {
      float x, y, lengthSquared;
      do {
        x = rand.Float() * 2.f - 1.f;
        y = rand.Float() * 2.f - 1.f;
        lengthSquared = x * x + y * y;
      } while (lengthSquared >= 1.f);
      const float scale = __builtin_sqrtf(log10f(lengthSquared) * -2.f / lengthSquared);
      float value = x * scale / 1.5f;
      float spare = y * scale / 1.5f;
      if (value > 1.f) {
        value = 1.f;
      }
      if (spare > 1.f) {
        spare = 1.f;
      }
      if (spare <= -1.f) {
        spare = -1.f;
      }
      if (value <= -1.f) {
        value = -1.f;
      }
      mSpare = spare;
      mValues[4] = value;
    } else {
      mValues[4] = mSpare;
      mSpare = kNoSpare;
    }
  } while (!LooksRandom());
  return mValues[4];
}

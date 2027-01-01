#include "Kyoto/SHysteresisData.hpp"

static const float kUnit = 1000000.f;
static const int kOffset = 2000000; // so that small negative ones round down too

float SHysteresisData::Update(float value) {
  const int step = int(mStep * kUnit);
  const int half = step / 2;
  const int position = int(value * kUnit) + kOffset;
  if (mIsRising) {
    const int steps = position / step;
    if (steps > mSteps) {
      mSteps = steps;
    } else {
      const int back = (position + half) / step;
      if (back < mSteps) {
        mIsRising = false;
        mSteps = back;
      }
    }
  } else {
    const int steps = (position + half) / step;
    if (steps < mSteps) {
      mSteps = steps;
    } else {
      const int back = position / step;
      if (back > mSteps) {
        mIsRising = true;
        mSteps = back;
      }
    }
  }
  return float(mSteps * step - kOffset) / kUnit;
}

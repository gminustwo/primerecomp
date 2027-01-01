#pragma once

#include "types.h"

namespace NParticle {

struct SUVDataRaw {
  SUVDataRaw();

  const float* mUV; // the names are guesses
  const float* mIndUV;
};

// Where each particle's part of the pictures is: five numbers in a row. The names of the members are guesses.
struct SUVData {
  SUVData();

  void SetDynamicUV(const float* uv, int stride);
  void SetDynamicIndUV(const float* uv, int stride);

  const float* mUV;
  const float* mIndUV;
  int mUVStride; // in floats, to the next particle's. 0: all have the same
  int mIndUVStride;
};
CHECK_SIZEOF(SUVData, 0x18);

} // namespace NParticle

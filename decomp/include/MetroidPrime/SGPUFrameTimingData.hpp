#pragma once

#include "types.h"

// How long the graphics processor took for a frame. The names of the fields are guesses.
struct SGPUFrameTimingData {
  SGPUFrameTimingData();

  float CalculateGPUAvailabilityScale() const; // 0 when nothing is left
  float CalculateGPUAvailabilityMS() const;
  float CalculateGPUFrameTimeInSeconds() const;
  float CalculateGPULastUpdatedFrameTimeInSeconds() const;

  uint x0_;
  uint x4_;
  float mFrameTimeMS;
  float mLastUpdatedFrameTimeMS;
};
CHECK_SIZEOF(SGPUFrameTimingData, 0x10);

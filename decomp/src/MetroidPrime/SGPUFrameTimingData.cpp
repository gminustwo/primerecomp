#include "MetroidPrime/SGPUFrameTimingData.hpp"

#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"

SGPUFrameTimingData::SGPUFrameTimingData() : x0_(0), x4_(0), mFrameTimeMS(0.f), mLastUpdatedFrameTimeMS(0.f) {}

float SGPUFrameTimingData::CalculateGPUAvailabilityScale() const {
  const float least = NRenderDebugDefaults::skGPUAvailabilityMinTimeMS;
  if (mFrameTimeMS <= least) {
    return 1.f;
  }
  return 1.f - __builtin_fminf((mFrameTimeMS - least) / (NRenderDebugDefaults::skGPUAvailabilityMaxTimeMS - least), 1.f);
}

float SGPUFrameTimingData::CalculateGPUAvailabilityMS() const {
  const float most = NRenderDebugDefaults::skGPUAvailabilityMaxTimeMS;
  return mFrameTimeMS >= most ? 0.f : most - mFrameTimeMS;
}

float SGPUFrameTimingData::CalculateGPUFrameTimeInSeconds() const { return mFrameTimeMS * 0.001f; }

float SGPUFrameTimingData::CalculateGPULastUpdatedFrameTimeInSeconds() const {
  return mLastUpdatedFrameTimeMS * 0.001f;
}

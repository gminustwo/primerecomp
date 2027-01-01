#pragma once

#include "rstl/enum_bit_field.hpp"
#include "types.h"

class CGraphicsDeviceContext;

namespace NGraphicsPerf {
// The names are guesses. Those between are the counters of the console's graphics library with the same numbers.
enum EMetric { kM_GpuTime, kM_SamplesPassed, kM_FirstCounter, kM_LastCounter = 14, kM_ZCull0, kM_ZCull3 = 18, kM_Count };
enum EMetricSet { kMS_GpuTime, kMS_1, kMS_2, kMS_3 };
typedef rstl::enum_bit_field< EMetric, ulong, kM_Count > TMetricMask;

// Counts what the graphics processor does between two places. The numbers come later.
class CGraphicsProfile {
public:
  virtual ~CGraphicsProfile() {}
  virtual void Begin(CGraphicsDeviceContext& context) = 0;
  virtual void End(CGraphicsDeviceContext& context) = 0;
  virtual bool IsComplete(CGraphicsDeviceContext& context) const = 0;
  virtual void RebaseWithNewContext(CGraphicsDeviceContext& context) = 0;
  virtual uint GetPassCount() const = 0;
  virtual void SetMetricMask(TMetricMask mask) = 0;
  virtual TMetricMask GetMetricMask() const = 0;
  virtual bool GetMetricU64(EMetric metric, ulong& out) const = 0;
  virtual bool GetMetricF32(EMetric metric, float& out) const = 0;
};

TMetricMask convert_to_metric_mask(EMetricSet set);
float get_gpu_time_in_milliseconds(const CGraphicsProfile& profile);
} // namespace NGraphicsPerf

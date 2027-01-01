#include "Kyoto/Graphics/NGraphicsPerf.hpp"

namespace NGraphicsPerf {

TMetricMask convert_to_metric_mask(EMetricSet set) {
  struct SEntry { // the names are guesses
    EMetricSet mSet;
    TMetricMask mMask;
  };
  static const SEntry skMasks[] = {
      {kMS_GpuTime, TMetricMask(0x1)}, {kMS_1, TMetricMask(0x78102)}, {kMS_2, TMetricMask(0x1f0)}, {kMS_3, TMetricMask(0x7e0c)}};
  return skMasks[set].mMask;
}

float get_gpu_time_in_milliseconds(const CGraphicsProfile& profile) {
  ulong microseconds = 0;
  return profile.GetMetricU64(kM_GpuTime, microseconds) ? float(microseconds) / 1000.0f : 0.0f;
}

} // namespace NGraphicsPerf

#pragma once

#include "Kyoto/Graphics/SVolumetricFogData.hpp"
#include "types.h"

namespace NVolumetricFogInterpolation {
struct SVolumetricFogInterpolationData {
  SVolumetricFogDynamicData mStart;
  SVolumetricFogDynamicData mCurrent;
  bool mDone = false;
};
CHECK_OFFSETOF(SVolumetricFogInterpolationData, mCurrent, 0x15c);
CHECK_OFFSETOF(SVolumetricFogInterpolationData, mDone, 0x2b8);

void interpolate_by_phase(const SVolumetricFogDynamicData& to, const SVolumetricFogDynamicData& from, float phase,
                          SVolumetricFogDynamicData& out);
// The same without fog in it.
SVolumetricFogDynamicData compute_empty_volumetric_fog(const SVolumetricFogDynamicData& fog);
} // namespace NVolumetricFogInterpolation

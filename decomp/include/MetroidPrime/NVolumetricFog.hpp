#pragma once

#include "MetroidPrime/NVolumetricFogInterpolation.hpp"
#include "types.h"

class CColor4f;
class CMayaSpline;
class CVector3f;

namespace NVolumetricFog {
// Where one of SVolumetricFogDynamicData's attenuations is.
float distance_from_rasterized_spline_index(uint index, float distance);
// The colors are the fog's own and that of its light; the last two are where it begins and ends to fade.
void init_dyn_data(SVolumetricFogDynamicData& data, float f1, float f2, float f3, float f4, float f5,
                   const CVector3f& wind, const CColor4f& color, const CColor4f& lightColor, float f6, bool b1,
                   float f7, float f8, const CMayaSpline& spline, bool fade, float fadeStart, float fadeEnd);
} // namespace NVolumetricFog

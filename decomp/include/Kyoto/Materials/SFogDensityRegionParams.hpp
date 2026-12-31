#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"

namespace NMaterialFeatures {

// A place where the fog is thicker, or thinner.
struct SFogDensityRegionParams {
  SFogDensityRegionParams();

  CTransform4f mTransform;
  CVector4f x30_;
  CVector4f x40_;
  CVector4f x50_;
};
CHECK_SIZEOF(SFogDensityRegionParams, 0x60);

} // namespace NMaterialFeatures

#pragma once

#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

enum EThermalMaterial { kTM_Original, kTM_Override }; // the names are guesses

// How hot a model looks in the thermal visor. The names of the fields are guesses.
struct SModelThermalParams {
  SModelThermalParams(float heat, float bias, EThermalMaterial material,
                      const rstl::optional_object< CVector4f >& x);

  static SModelThermalParams DefaultOriginal();
  static SModelThermalParams DefaultOverride();
  static SModelThermalParams OverrideWithThermalHeat(float alpha, float heat);

  float mHeat;
  float mBias;
  EThermalMaterial mMaterial;
  rstl::optional_object< CVector4f > xc_;
};
CHECK_SIZEOF(SModelThermalParams, 0x20);

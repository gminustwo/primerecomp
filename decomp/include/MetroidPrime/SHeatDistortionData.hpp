#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// How a texture bends the picture. The names of the fields are guesses.
struct SHeatDistortionData {
  SHeatDistortionData();

  CVector2f mOffset;
  CVector2f mScale;
  rstl::optional_object< CToken > mTexture;
  bool mDebug;
};
CHECK_SIZEOF(SHeatDistortionData, 0x28);
CHECK_OFFSETOF(SHeatDistortionData, mDebug, 0x24);

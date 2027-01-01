#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// What one mark has of its own beside its material. The names of the members are guesses.
class CDecalMaterialOverride {
public:
  CDecalMaterialOverride();
  ~CDecalMaterialOverride();

  rstl::single_ptr< CMaterialInstanceData > mMaterialData;
  rstl::reserved_vector< CVector4f, 3 > mTextureTransforms;
  float mAlpha;
};
CHECK_SIZEOF(CDecalMaterialOverride, 0x40);
CHECK_OFFSETOF(CDecalMaterialOverride, mAlpha, 0x3c);

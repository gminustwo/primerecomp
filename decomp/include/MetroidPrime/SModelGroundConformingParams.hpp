#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "types.h"

// The heights of the ground under a model that follows it. The names of the fields are guesses.
struct SModelGroundConformingParams {
  SModelGroundConformingParams(const CTransform4f& xf, const CVector4f& dimensions, const CToken& texture);

  CTransform4f mTransform;
  CVector4f mDimensions;
  CToken mTexture;
};
CHECK_SIZEOF(SModelGroundConformingParams, 0x50);

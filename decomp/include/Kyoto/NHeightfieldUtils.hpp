#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "types.h"

namespace NHeightfieldUtils {

// The ground of a room as a picture of its heights. The names of the fields are guesses.
struct SSimpleHeightfieldData {
  inline SSimpleHeightfieldData()
  : mTexture(CObjectId::Invalid())
  , mTransform(CTransform4f::skIdentity)
  , mX(1.f)
  , mZ(0.f)
  , mW(0.f)
  , mSamples(0)
  , x50_(0) {}

  CObjectId mTexture;
  CTransform4f mTransform;
  // For CHeightfieldMaterialData::MakeDimensionData
  float mX;
  float mZ;
  float mW;
  int mSamples;
  int x50_;
};
CHECK_SIZEOF(SSimpleHeightfieldData, 0x54);

CPlane get_heightfield_plane(const SSimpleHeightfieldData& data);

} // namespace NHeightfieldUtils

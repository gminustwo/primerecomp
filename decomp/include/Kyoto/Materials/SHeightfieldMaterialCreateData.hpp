#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "types.h"

class IObjectStore;

// Heights from a texture. The names of the fields are those of the scene node's functions, or guesses.
struct SHeightfieldMaterialCreateData {
  SHeightfieldMaterialCreateData(const CObjectId& resourceId, const CObjectId& requesterId, IObjectStore& store,
                                 const CTransform4f& xf, float metersPerSample, float elevationMin,
                                 float elevationRange);

  CObjectId mResourceId;
  CObjectId mRequesterId;
  IObjectStore* mStore;
  CTransform4f mTransform;
  float mMetersPerSample;
  float mElevationMin;
  float mElevationRange;
};
CHECK_SIZEOF(SHeightfieldMaterialCreateData, 0x68);

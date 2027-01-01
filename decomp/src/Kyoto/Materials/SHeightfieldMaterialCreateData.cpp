#include "Kyoto/Materials/SHeightfieldMaterialCreateData.hpp"

SHeightfieldMaterialCreateData::SHeightfieldMaterialCreateData(const CObjectId& resourceId,
                                                               const CObjectId& requesterId, IObjectStore& store,
                                                               const CTransform4f& xf, float metersPerSample,
                                                               float elevationMin, float elevationRange)
: mResourceId(resourceId)
, mRequesterId(requesterId)
, mStore(&store)
, mTransform(xf)
, mMetersPerSample(metersPerSample)
, mElevationMin(elevationMin)
, mElevationRange(elevationRange) {}

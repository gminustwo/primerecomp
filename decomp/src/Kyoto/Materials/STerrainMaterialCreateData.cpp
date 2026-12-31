#include "Kyoto/Materials/STerrainMaterialCreateData.hpp"

STerrainMaterialCreateData::STerrainMaterialCreateData(
    float splatBlendRange, float imageryDistance, NTerrainFormat::ETerrainLODMeshExtent meshExtent,
    NTerrainFormat::ETerrainLODMeshExtent blendExtent, const CTransform4f& xf, const CObjectId& staticBaseColor,
    const CObjectId& staticMetal, const CObjectId& staticNormal, const CObjectId& splatBaseColor,
    const CObjectId& splatNormal, const CObjectId& splatMetallic, const CObjectId& requester, const CObjectId& terrain,
    IObjectStore& store)
: mSplatBlendRange(splatBlendRange)
, mImageryDistance(imageryDistance)
, mMeshExtent(meshExtent)
, mBlendExtent(blendExtent)
, mTransform(xf)
, mStaticBaseColor(staticBaseColor)
, mStaticMetal(staticMetal)
, mStaticNormal(staticNormal)
, mSplatBaseColor(splatBaseColor)
, mSplatNormal(splatNormal)
, mSplatMetallic(splatMetallic)
, mRequester(requester)
, mTerrain(terrain)
, mStore(&store) {}

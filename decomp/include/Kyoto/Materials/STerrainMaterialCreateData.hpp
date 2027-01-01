#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Terrain/NTerrainFormat.hpp"
#include "types.h"

class IObjectStore;

// What a terrain is made from. The names of the fields are guesses.
struct STerrainMaterialCreateData {
  STerrainMaterialCreateData(float splatBlendRange, float imageryDistance,
                             NTerrainFormat::ETerrainLODMeshExtent meshExtent,
                             NTerrainFormat::ETerrainLODMeshExtent blendExtent, const CTransform4f& xf,
                             const CObjectId& staticBaseColor, const CObjectId& staticMetal,
                             const CObjectId& staticNormal, const CObjectId& splatBaseColor,
                             const CObjectId& splatNormal, const CObjectId& splatMetallic, const CObjectId& requester,
                             const CObjectId& terrain, IObjectStore& store);

  float mSplatBlendRange;
  float mImageryDistance;
  NTerrainFormat::ETerrainLODMeshExtent mMeshExtent;
  NTerrainFormat::ETerrainLODMeshExtent mBlendExtent;
  CTransform4f mTransform;
  CObjectId mStaticBaseColor;
  CObjectId mStaticMetal;
  CObjectId mStaticNormal;
  CObjectId mSplatBaseColor;
  CObjectId mSplatNormal;
  CObjectId mSplatMetallic;
  CObjectId mRequester;
  CObjectId mTerrain;
  IObjectStore* mStore;
};
CHECK_SIZEOF(STerrainMaterialCreateData, 0xc8);

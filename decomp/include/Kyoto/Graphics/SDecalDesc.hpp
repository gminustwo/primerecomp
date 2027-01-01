#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

// A mark on what is around it. The names of the fields are guesses.
struct SDecalDesc {
  SDecalDesc(const CTransform4f& xf, const CVector3f& halfSize, int storeId, const CObjectId& areaId,
             const CObjectId& textureId, const CObjectId& secondTextureId, float x84, bool x8e, bool x8f, bool x90);

  SDecalDesc(const CTransform4f& xf, const CVector3f& halfSize, int storeId, const CObjectId& areaId,
             const CObjectId& materialId, CRelAngle angle, short x8c, bool active);

  bool x0_; // made with a material
  CTransform4f mTransform;
  CVector3f mHalfSize;
  int mStoreId;
  CObjectId mAreaId;
  CObjectId mMaterialId;
  CObjectId mTextureId;
  CObjectId mSecondTextureId;
  float x84_;
  CRelAngle mAngle;
  ushort x8c_;
  bool x8e_;
  bool x8f_;
  bool x90_;
};
CHECK_SIZEOF(SDecalDesc, 0x94);

#include "Kyoto/Graphics/SDecalDesc.hpp"

#include "Kyoto/Graphics/CDecalMaterialOverride.hpp"

SDecalDesc::SDecalDesc(const CTransform4f& xf, const CVector3f& halfSize, int storeId, const CObjectId& areaId,
                       const CObjectId& materialId, CRelAngle angle, short x8c, bool active)
: x0_(true)
, mTransform(xf)
, mHalfSize(halfSize)
, mStoreId(storeId)
, mAreaId(areaId)
, mMaterialId(materialId)
, mTextureId(CObjectId::Invalid())
, mSecondTextureId(CObjectId::Invalid())
, x84_(0.f)
, mAngle(angle)
, x8c_(x8c)
, x8e_(false)
, x8f_(true)
, x90_(active) {}

SDecalDesc::SDecalDesc(const CTransform4f& xf, const CVector3f& halfSize, int storeId, const CObjectId& areaId,
                       const CObjectId& textureId, const CObjectId& secondTextureId, float x84, bool x8e, bool x8f,
                       bool x90)
: x0_(false)
, mTransform(xf)
, mHalfSize(halfSize)
, mStoreId(storeId)
, mAreaId(areaId)
, mMaterialId(CObjectId::Invalid())
, mTextureId(textureId)
, mSecondTextureId(secondTextureId)
, x84_(x84)
, mAngle(CRelAngle::FromRadians(0.f))
, x8c_(0)
, x8e_(x8e)
, x8f_(x8f)
, x90_(x90) {}

CDecalMaterialOverride::CDecalMaterialOverride() : mAlpha(1.f) {}

CDecalMaterialOverride::~CDecalMaterialOverride() {}

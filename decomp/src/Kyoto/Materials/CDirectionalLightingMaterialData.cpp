#include "Kyoto/Materials/CDirectionalLightingMaterialData.hpp"

SDirectionalLightShadowMapData::SDirectionalLightShadowMapData()
: mTexture(0)
, x8_(0)
, mRect(CVector4f::skZeroVector)
, mCascadeRanges(1.0e12f, 1.0e12f, 1.0e12f, 1.0e12f)
, mViewToShadowMap0(CMatrix4f::skIdentity)
, mViewToShadowMap1(CMatrix4f::skIdentity)
, mViewToShadowMap2(CMatrix4f::skIdentity)
, mViewToShadowMap3(CMatrix4f::skIdentity)
, mDecayRange(CVector2f::skZeroVector)
, x138_(0)
, mColor(0.0f, 0.0f, 0.0f, 1.0f) {}

CDirectionalLightingMaterialData::SDirectionalLights::SDirectionalLights() {}

CDirectionalLightingMaterialData::SDirectionalShadowMapLights::SDirectionalShadowMapLights() {}

CDirectionalLightingMaterialData::CDirectionalLightingMaterialData(EMaterialDataId id)
: CMaterialData(id, kMDT_CPLX) {}

CDirectionalLightingMaterialData::CDirectionalLightingMaterialData(
    CDirectionalLightingMaterialData&& other) = default;

CDirectionalLightingMaterialData&
CDirectionalLightingMaterialData::operator=(CDirectionalLightingMaterialData&& other) = default;

CDirectionalLightingMaterialData::SDirectionalShadowMapLights&
CDirectionalLightingMaterialData::SDirectionalShadowMapLights::operator=(
    SDirectionalShadowMapLights&& other) = default;

CDirectionalLightingMaterialData::~CDirectionalLightingMaterialData() {}

CDirectionalLightingMaterialData::SDirectionalShadowMapLights::~SDirectionalShadowMapLights() {}

const CDirectionalLightingMaterialData::SDirectionalLights&
CDirectionalLightingMaterialData::GetDirectionalLights() const {
  return mLights;
}

void CDirectionalLightingMaterialData::SetDirectionalLights(SDirectionalLights&& lights) {
  mLights = static_cast< SDirectionalLights&& >(lights);
}

const CDirectionalLightingMaterialData::SDirectionalShadowMapLights&
CDirectionalLightingMaterialData::GetDirectionalShadowMapLights() const {
  return mShadowMapLights;
}

void CDirectionalLightingMaterialData::SetDirectionalShadowMapLights(
    SDirectionalShadowMapLights&& lights) {
  mShadowMapLights = static_cast< SDirectionalShadowMapLights&& >(lights);
}

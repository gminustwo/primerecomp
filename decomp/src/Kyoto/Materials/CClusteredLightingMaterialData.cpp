#include "Kyoto/Materials/CClusteredLightingMaterialData.hpp"

SClusteredPointShadowMapData::SClusteredPointShadowMapData()
: mTexture(0)
, x8_(0)
, mRect(CVector4f::skZeroVector)
, mViewToLight(CMatrix4f::skIdentity)
, mColor(0.0f, 0.0f, 0.0f, 1.0f)
, mProjParams(CVector4f::skZeroVector) {}

SClusteredPointShadowMapData::SClusteredPointShadowMapData(ulong texture, const CVector4f& rect,
                                                           const CMatrix4f& viewToLight,
                                                           const CColor4f& color,
                                                           const CVector4f& projParams)
: mTexture(texture)
, x8_(0)
, mRect(rect)
, mViewToLight(viewToLight)
, mColor(color)
, mProjParams(projParams) {}

SClusteredSpotShadowMapData::SClusteredSpotShadowMapData()
: mTexture(0)
, x8_(0)
, mRect(CVector4f::skZeroVector)
, mViewToShadowMap(CMatrix4f::skIdentity)
, mColor(0.0f, 0.0f, 0.0f, 1.0f) {}

SClusteredSpotShadowMapData::SClusteredSpotShadowMapData(ulong texture, const CVector4f& rect,
                                                         const CMatrix4f& viewToShadowMap,
                                                         const CColor4f& color)
: mTexture(texture), x8_(0), mRect(rect), mViewToShadowMap(viewToShadowMap), mColor(color) {}

CClusteredLightingMaterialData::CClusteredLightingMaterialData(EMaterialDataId id)
: CMaterialData(id, kMDT_CPLX)
, mClusterSizeParams(CVector4f::skZeroVector)
, mClusterDepthParams(CVector4f::skZeroVector)
, mClusterIndexParams(int(CVector4f::skZeroVector.GetX()), int(CVector4f::skZeroVector.GetY()),
                      int(CVector4f::skZeroVector.GetZ()), int(CVector4f::skZeroVector.GetW()))
, mLightMaskSource(NClusteredLighting::kLMS_Texture)
, mHasShadowMapLights(false) {}

CClusteredLightingMaterialData::~CClusteredLightingMaterialData() {}

void CClusteredLightingMaterialData::SetClusterLightMaskSource(
    NClusteredLighting::ELightMaskSrc source) {
  mLightMaskSource = source;
}

void CClusteredLightingMaterialData::SetClusterLightMaskTexture(
    NClusteredLighting::ELightGroup group, const TTexture& texture) {
  mLightMaskTextures[group] = texture;
}

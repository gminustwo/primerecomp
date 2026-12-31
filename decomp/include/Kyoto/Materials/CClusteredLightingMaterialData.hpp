#pragma once

#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CLightMaterialData.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/CVector4i.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"

namespace NClusteredLighting {
// Where the lights that reach a cluster are kept, and which lights they are. The values' names are
// guesses.
enum ELightMaskSrc { kLMS_Texture, kLMS_Buffer };
enum ELightGroup { kLG_Unshadowed, kLG_ShadowMapped, kLG_Count };
} // namespace NClusteredLighting

// One light's shadow map for the shader. The names of the fields are guesses.
struct SClusteredPointShadowMapData {
  SClusteredPointShadowMapData();
  SClusteredPointShadowMapData(ulong texture, const CVector4f& rect, const CMatrix4f& viewToLight,
                               const CColor4f& color, const CVector4f& projParams);

  ulong mTexture;
  ulong x8_;
  CVector4f mRect;
  CMatrix4f mViewToLight;
  CColor4f mColor;
  CVector4f mProjParams;
};
CHECK_SIZEOF(SClusteredPointShadowMapData, 0x80);

struct SClusteredSpotShadowMapData {
  SClusteredSpotShadowMapData();
  SClusteredSpotShadowMapData(ulong texture, const CVector4f& rect,
                              const CMatrix4f& viewToShadowMap, const CColor4f& color);

  ulong mTexture;
  ulong x8_;
  CVector4f mRect;
  CMatrix4f mViewToShadowMap;
  CColor4f mColor;
};
CHECK_SIZEOF(SClusteredSpotShadowMapData, 0x70);

// All lights of a view, with a list of them for each cluster the view is divided into.
class CClusteredLightingMaterialData : public CMaterialData {
public:
  typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;
  typedef CLightMaterialData::SCachedLight SCachedLight;

  // The lights of one kind with a shadow map, and their maps.
  template < typename TShadow >
  struct TShadowMapLights {
    rstl::vector< SCachedLight > mLights;
    rstl::vector< TShadow > mShadows;
    rstl::vector< TTexture > mTextures; // so that they stay
    TTexture mSharedTexture;
    rstl::rc_ptr< CGraphicsTextureSampler > mSharedSampler;
  };

  CClusteredLightingMaterialData(EMaterialDataId id);
  ~CClusteredLightingMaterialData() override;

  void SetClusterLightMaskSource(NClusteredLighting::ELightMaskSrc source);
  void SetClusterLightMaskTexture(NClusteredLighting::ELightGroup group, const TTexture& texture);

  inline CVector4f& ClusterSizeParams() { return mClusterSizeParams; }
  inline CVector4f& ClusterDepthParams() { return mClusterDepthParams; }
  inline CVector4i& ClusterIndexParams() { return mClusterIndexParams; }
  inline void SetHasShadowMapLights(bool has) { mHasShadowMapLights = has; }
  inline rstl::vector< SCachedLight >& UnshadowedLights() { return mUnshadowedLights; }
  inline TShadowMapLights< SClusteredSpotShadowMapData >& SpotLights() { return mSpotLights; }
  inline TShadowMapLights< SClusteredPointShadowMapData >& PointLights() { return mPointLights; }

  inline const CVector4f& GetClusterSizeParams() const { return mClusterSizeParams; }
  inline const CVector4f& GetClusterDepthParams() const { return mClusterDepthParams; }
  inline const CVector4i& GetClusterIndexParams() const { return mClusterIndexParams; }
  inline NClusteredLighting::ELightMaskSrc GetClusterLightMaskSource() const {
    return mLightMaskSource;
  }
  inline const TTexture& GetClusterLightMaskTexture(NClusteredLighting::ELightGroup group) const {
    return mLightMaskTextures[group];
  }
  inline bool HasShadowMapLights() const { return mHasShadowMapLights; }
  inline const rstl::vector< SCachedLight >& GetUnshadowedLights() const {
    return mUnshadowedLights;
  }
  inline const TShadowMapLights< SClusteredSpotShadowMapData >& GetSpotLights() const {
    return mSpotLights;
  }
  inline const TShadowMapLights< SClusteredPointShadowMapData >& GetPointLights() const {
    return mPointLights;
  }

private:
  CVector4f mClusterSizeParams;
  CVector4f mClusterDepthParams;
  CVector4i mClusterIndexParams;
  NClusteredLighting::ELightMaskSrc mLightMaskSource;
  TTexture mLightMaskTextures[NClusteredLighting::kLG_Count];
  bool mHasShadowMapLights;
  rstl::vector< SCachedLight > mUnshadowedLights;
  TShadowMapLights< SClusteredSpotShadowMapData > mSpotLights;
  TShadowMapLights< SClusteredPointShadowMapData > mPointLights;
};
CHECK_SIZEOF(CClusteredLightingMaterialData, 0x120);

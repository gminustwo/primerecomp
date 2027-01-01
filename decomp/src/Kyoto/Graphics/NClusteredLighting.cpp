#include "Kyoto/Graphics/NClusteredLighting.hpp"

#include "Kyoto/Graphics/CClusteredData.hpp"
#include "Kyoto/Graphics/CLightSceneNode.hpp"
#include "Kyoto/Graphics/NShadowMap.hpp"
#include "Kyoto/Graphics/TextureUtil.hpp"
#include "Kyoto/Materials/CShadowMaterialData.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/CVector4i.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

typedef CClusteredLightingMaterialData::SCachedLight SCachedLight;
typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;

static inline rstl::vector< SCachedLight > CacheLights(const CClusteredData::TLightNodes& nodes,
                                                       const CTransform4f& worldToView) {
  rstl::vector< SCachedLight > lights;
  lights.resize_uninitialized(ulong(nodes.size()));
  uint i = 0;
  for (const CLightSceneNode* node : nodes) {
    SCachedLight::Initialize(worldToView, node->GetLight(), lights[i]);
    ++i;
  }
  return lights;
}

rstl::auto_ptr< CClusteredLightingMaterialData >
NClusteredLighting::build_clustered_light_material_data(const CClusteredData& data, const CTransform4f& worldToView) {
  rstl::auto_ptr< CClusteredLightingMaterialData > result(NEW CClusteredLightingMaterialData(EMaterialDataId(0x62)));
  const uint countX = data.mClusterCountX;
  const uint countY = data.mClusterCountY;
  result->ClusterSizeParams() =
      CVector4f(FastReciprocalF(float(data.mTileWidth)), FastReciprocalF(float(data.mTileHeight)),
                float(data.mClusterCountX), float(data.mClusterCountY));
  result->ClusterDepthParams() =
      CVector4f(FastReciprocalF(data.mDepthPower), data.mDepthScale, data.mDepthNear, data.mDepthRange);
  result->ClusterIndexParams().SetX(int(countX * countY));
  result->ClusterIndexParams().SetY(int(countX));
  uint notBaked = 0;
  for (int i = 0; i < data.mUnshadowedLights.size(); ++i) {
    notBaked |= data.mUnshadowedLights[i]->IsBaked() ? 0 : 1 << i;
  }
  result->ClusterIndexParams().SetZ(int(notBaked));
  result->SetClusterLightMaskSource(data.mLightMaskSource);
  if (data.mLightMaskSource == kLMS_Texture) {
    result->SetClusterLightMaskTexture(kLG_Unshadowed, data.mLightMaskTextures[kLG_Unshadowed]);
  }
  result->UnshadowedLights() = CacheLights(data.mUnshadowedLights, worldToView);

  result->SetHasShadowMapLights(data.mSpotLights.mShadows.size() != 0 || data.mPointLights.mShadows.size() != 0);
  if (data.mSpotLights.mShadows.size() == 0 && data.mPointLights.mShadows.size() == 0) {
    return result;
  }
  if (data.mLightMaskSource == kLMS_Texture) {
    result->SetClusterLightMaskTexture(kLG_ShadowMapped, data.mLightMaskTextures[kLG_ShadowMapped]);
  }

  result->SpotLights().mLights = CacheLights(data.mSpotLights.mLights, worldToView);
  {
    rstl::vector< SClusteredSpotShadowMapData > shadows;
    rstl::vector< TTexture > textures;
    shadows.reserve(ulong(data.mSpotLights.mShadows.size()));
    textures.reserve(ulong(data.mSpotLights.mShadows.size()));
    for (const rstl::auto_ptr< CShadowMaterialData >& shadow : data.mSpotLights.mShadows) {
      const SShadowMaterialData_SpotLight_ShadowMap& map =
          static_cast< const CShadowMaterialData_SpotLight_ShadowMap* >(shadow.get())->GetData();
      const ulong texture = NShadowMap::build_texture_handle(*map.mTexture, *map.mSampler);
      shadows.emplace_back(texture, NTextureUtil::build_texture_size_params(*map.mTexture), map.mViewToShadowMap,
                           map.mShadowColor);
      textures.push_back(map.mTexture);
    }
    result->SpotLights().mShadows = rstl::move(shadows);
    result->SpotLights().mTextures = rstl::move(textures);
    result->SpotLights().mSharedTexture = data.mSpotLights.mSharedTexture;
    result->SpotLights().mSharedSampler = data.mSpotLights.mSharedSampler;
  }

  result->PointLights().mLights = CacheLights(data.mPointLights.mLights, worldToView);
  {
    rstl::vector< SClusteredPointShadowMapData > shadows;
    rstl::vector< TTexture > textures;
    shadows.reserve(ulong(data.mPointLights.mShadows.size()));
    textures.reserve(ulong(data.mPointLights.mShadows.size()));
    for (const rstl::auto_ptr< CShadowMaterialData >& shadow : data.mPointLights.mShadows) {
      const SShadowMaterialData_PointLight_ShadowMap& map =
          static_cast< const CShadowMaterialData_PointLight_ShadowMap* >(shadow.get())->GetData();
      const ulong texture = NShadowMap::build_texture_handle(*map.mTexture, *map.mSampler);
      const CVector4f rect = NTextureUtil::build_texture_size_params(*map.mTexture);
      shadows.emplace_back(texture, rect, map.mViewToLight, map.mShadowColor,
                           NShadowMap::build_point_light_shadow_proj_params(map));
      textures.push_back(map.mTexture);
    }
    result->PointLights().mShadows = rstl::move(shadows);
    result->PointLights().mTextures = rstl::move(textures);
    result->PointLights().mSharedTexture = data.mPointLights.mSharedTexture;
    result->PointLights().mSharedSampler = data.mPointLights.mSharedSampler;
  }
  return result;
}

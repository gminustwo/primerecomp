#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Materials/CClusteredLightingMaterialData.hpp"
#include "Kyoto/Materials/FeatureBinding.hpp"

namespace NMaterialFeatures {

int CFeatureClusteredDynamicLights::SelectOption(const CMaterialInstance& material,
                                                 const TFeatureDataIds& dataIds,
                                                 const uint& available) const {
  const auto* data =
      static_cast< const CClusteredLightingMaterialData* >(material.GetComplexData(dataIds[0]));
  if (data != nullptr) {
    const bool usesTexture =
        data->GetClusterLightMaskSource() == NClusteredLighting::kLMS_Texture;
    if (usesTexture && data->HasShadowMapLights() &&
        IsAvailable(available, kO_IncludeShadowedLights_LightMaskTexture)) {
      return kO_IncludeShadowedLights_LightMaskTexture;
    }
    if (usesTexture && IsAvailable(available, kO_ExcludeShadowedLights_LightMaskTexture)) {
      return kO_ExcludeShadowedLights_LightMaskTexture;
    }
  }
  for (int i = kO_No; i <= kO_IncludeShadowedLights_LightMaskTexture; ++i) {
    if (IsAvailable(available, i)) {
      return i;
    }
  }
  return -1;
}

static inline void BindOrZero(CShaderVariableBinder& binder, const CShaderVariable& var,
                              const CGraphicsTextureToken* texture) {
  if (texture == nullptr) {
    texture = CGraphicsUtilCache::Get()->GetZeroTexture().get();
  }
  binder.BindTexture(var, *texture);
}

// The texture all shadow maps of one kind are in, if the shader has it.
static inline void BindSharedTexture(CShaderVariableBinder& binder, const CShaderVariable& var,
                                     const CGraphicsTextureToken* texture,
                                     const CGraphicsTextureSampler* sampler) {
  if (texture == nullptr) {
    binder.BindTexture(var, *CGraphicsUtilCache::Get()->GetWhiteTexture());
  } else if (sampler != nullptr) {
    binder.BindTextureAndSampler(var, *texture, *sampler);
  } else {
    binder.BindTexture(var, *texture);
  }
}

template < typename T >
static inline void BindOne(CShaderVariableBinder& binder, const CShaderVariable& var,
                           const T& item) {
  binder.BindMem32(var, 0, &item, sizeof(item));
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureClusteredDynamicLights) {
  if (option != kO_ExcludeShadowedLights_LightMaskTexture &&
      option != kO_IncludeShadowedLights_LightMaskTexture) {
    return nullptr;
  }
  return MATERIAL_BIND {
    typedef CLightMaterialData::SCachedLight SCachedLight;
    CShaderVariableBinder& b = binder.Binder();
    const bool usesTexture = option == kO_ExcludeShadowedLights_LightMaskTexture ||
                             option == kO_IncludeShadowedLights_LightMaskTexture;
    const bool hasShadowedLights = option == kO_IncludeShadowedLights_LightMaskTexture;
    const auto* data =
        static_cast< const CClusteredLightingMaterialData* >(material.GetComplexData(dataIds[0]));
    if (data == nullptr) {
      b.BindVector4f(vars[kSI_ClusterSizeParams], CVector4f::skZeroVector);
      b.BindVector4f(vars[kSI_ClusterDepthParams], CVector4f::skZeroVector);
      b.BindVector4i(vars[kSI_ClusterIndexParams], CVector4i::skZeroVector);
      if (usesTexture) {
        BindOrZero(b, vars[kSI_ClusterLightMask], nullptr);
      }
      BindOne(b, vars[kSI_UnshadowedLights], SCachedLight::BlackPointLight());
      if (hasShadowedLights) {
        BindOrZero(b, vars[kSI_ClusterShadowMapLightMask], nullptr);
        BindOne(b, vars[kSI_SpotShadowMapLights], SCachedLight::BlackPointLight());
        BindOne(b, vars[kSI_SpotShadowMapData], SClusteredSpotShadowMapData());
        if (vars[kSI_SpotSharedShadowMapTexture].IsValid()) {
          BindSharedTexture(b, vars[kSI_SpotSharedShadowMapTexture], nullptr, nullptr);
        }
        BindOne(b, vars[kSI_PointShadowMapLights], SCachedLight::BlackPointLight());
        BindOne(b, vars[kSI_PointShadowMapData], SClusteredPointShadowMapData());
        if (vars[kSI_PointSharedShadowMapTexture].IsValid()) {
          BindSharedTexture(b, vars[kSI_PointSharedShadowMapTexture], nullptr, nullptr);
        }
      }
      return true;
    }
    b.BindVector4f(vars[kSI_ClusterSizeParams], data->GetClusterSizeParams());
    b.BindVector4f(vars[kSI_ClusterDepthParams], data->GetClusterDepthParams());
    b.BindVector4i(vars[kSI_ClusterIndexParams], data->GetClusterIndexParams());
    if (usesTexture) {
      BindOrZero(b, vars[kSI_ClusterLightMask],
                 data->GetClusterLightMaskTexture(NClusteredLighting::kLG_Unshadowed).get());
    }
    BindItems(b, vars[kSI_UnshadowedLights], data->GetUnshadowedLights());
    if (hasShadowedLights) {
      BindOrZero(b, vars[kSI_ClusterShadowMapLightMask],
                 data->GetClusterLightMaskTexture(NClusteredLighting::kLG_ShadowMapped).get());
      const auto& spots = data->GetSpotLights();
      BindItems(b, vars[kSI_SpotShadowMapLights], spots.mLights);
      BindItems(b, vars[kSI_SpotShadowMapData], spots.mShadows);
      if (vars[kSI_SpotSharedShadowMapTexture].IsValid()) {
        BindSharedTexture(b, vars[kSI_SpotSharedShadowMapTexture], spots.mSharedTexture.get(),
                          spots.mSharedSampler.get());
      }
      const auto& points = data->GetPointLights();
      BindItems(b, vars[kSI_PointShadowMapLights], points.mLights);
      BindItems(b, vars[kSI_PointShadowMapData], points.mShadows);
      if (vars[kSI_PointSharedShadowMapTexture].IsValid()) {
        BindSharedTexture(b, vars[kSI_PointSharedShadowMapTexture], points.mSharedTexture.get(),
                          points.mSharedSampler.get());
      }
    }
    return true;
  };
}

template class TFeatureDefinitionBase< CFeatureClusteredDynamicLights >;

} // namespace NMaterialFeatures

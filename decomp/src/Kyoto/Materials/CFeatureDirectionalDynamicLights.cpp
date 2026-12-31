#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/NShadowMap.hpp"
#include "Kyoto/Materials/CDirectionalLightingMaterialData.hpp"
#include "Kyoto/Materials/FeatureBinding.hpp"
#include "Kyoto/Math/CVector4i.hpp"

namespace NMaterialFeatures {

typedef CLightMaterialData::SCachedLight SCachedLight;

// What the shader has room for.
static constexpr uint skMaxLights = 2;
static constexpr uint skMaxShadowMapLights = 1;

int CFeatureDirectionalDynamicLights::SelectOption(const CMaterialInstance& material,
                                                   const TFeatureDataIds& dataIds,
                                                   const uint& available) const {
  static constexpr uint kAnyLights =
      1 << kO_Yes | 1 << kO_Yes_1_Unshadowed | 1 << kO_Yes_1_ShadowMapped;
  const EMaterialDataId id = dataIds[0];
  int lights = 0;
  int shadowMapLights = 0;
  if (HasData(material, id) && (available & kAnyLights) != 0) {
    const auto* data =
        static_cast< const CDirectionalLightingMaterialData* >(material.GetComplexData(id));
    if (data != nullptr) {
      lights = data->GetDirectionalLights().mLights.size();
      shadowMapLights = data->GetDirectionalShadowMapLights().mLights.size();
    }
  }
  const bool none = lights == 0 && shadowMapLights == 0;
  if (none && IsAvailable(available, kO_No)) {
    return kO_No;
  }
  // Exactly one of a kind, then the general one, then what comes closest.
  if (lights == 1 && shadowMapLights == 0 && IsAvailable(available, kO_Yes_1_Unshadowed)) {
    return kO_Yes_1_Unshadowed;
  }
  if (shadowMapLights == 1 && lights == 0 && IsAvailable(available, kO_Yes_1_ShadowMapped)) {
    return kO_Yes_1_ShadowMapped;
  }
  if (IsAvailable(available, kO_Yes)) {
    return kO_Yes;
  }
  if (shadowMapLights == 0 && IsAvailable(available, kO_Yes_1_Unshadowed)) {
    return kO_Yes_1_Unshadowed;
  }
  if (lights == 0 && IsAvailable(available, kO_Yes_1_ShadowMapped)) {
    return kO_Yes_1_ShadowMapped;
  }
  if (!none) {
    if (IsAvailable(available, kO_Yes_1_ShadowMapped)) {
      return kO_Yes_1_ShadowMapped;
    }
    if (IsAvailable(available, kO_Yes_1_Unshadowed)) {
      return kO_Yes_1_Unshadowed;
    }
  }
  return SelectNone(available);
}

template < typename T >
static inline void BindFirstItems(CShaderVariableBinder& binder, const CShaderVariable& var,
                                  const rstl::vector< T >& items, uint max) {
  BindItems(binder, var, items.data(), uint(items.size()) < max ? items.size() : max, sizeof(T));
}

// The textures when there is no light with a shadow map.
static inline void BindDefaultTextures(CShaderVariableBinder& binder,
                                       const rstl::memory_array< const CShaderVariable >& vars) {
  typedef CFeatureDirectionalDynamicLights F;
  if (vars[F::kSI_ShadowMapDitherTexture].IsValid()) {
    binder.BindTexture(vars[F::kSI_ShadowMapDitherTexture],
                       *CGraphicsUtilCache::Get()->GetNoiseTexture(CGraphicsUtilCache::kNTT_Default));
  }
  if (vars[F::kSI_ShadowMapDitherTextureSizeParams].IsValid()) {
    binder.BindVector4f(vars[F::kSI_ShadowMapDitherTextureSizeParams], CVector4f::skZeroVector);
  }
  if (vars[F::kSI_SharedShadowMapTexture].IsValid()) {
    binder.BindTexture(vars[F::kSI_SharedShadowMapTexture],
                       *CGraphicsUtilCache::Get()->GetWhiteTexture());
  }
}

static inline void
BindShadowMapLights(CShaderVariableBinder& binder,
                    const rstl::memory_array< const CShaderVariable >& vars,
                    const CDirectionalLightingMaterialData& data) {
  typedef CFeatureDirectionalDynamicLights F;
  BindFirstItems(binder, vars[F::kSI_ShadowMapLights],
                 data.GetDirectionalShadowMapLights().mLights, skMaxShadowMapLights);
  BindFirstItems(binder, vars[F::kSI_ShadowMapData],
                 data.GetDirectionalShadowMapLights().mShadowMapData, skMaxShadowMapLights);
  if (vars[F::kSI_ShadowMapDitherTexture].IsValid()) {
    const CShaderVariable& var = vars[F::kSI_ShadowMapDitherTexture];
    if (data.GetDirectionalShadowMapLights().mDitherTexture.get() != nullptr) {
      binder.BindTexture(var, *data.GetDirectionalShadowMapLights().mDitherTexture);
    } else {
      binder.BindTexture(var, *CGraphicsUtilCache::Get()->GetNoiseTexture(CGraphicsUtilCache::kNTT_Default));
    }
  }
  if (vars[F::kSI_ShadowMapDitherTextureSizeParams].IsValid()) {
    const CShaderVariable& var = vars[F::kSI_ShadowMapDitherTextureSizeParams];
    if (data.GetDirectionalShadowMapLights().mDitherTexture.get() != nullptr) {
      binder.BindVector4f(var, NTextureUtil::build_texture_size_params(
                                   *data.GetDirectionalShadowMapLights().mDitherTexture));
    } else {
      binder.BindVector4f(var, CVector4f::skZeroVector);
    }
  }
  if (vars[F::kSI_SharedShadowMapTexture].IsValid()) {
    const CShaderVariable& var = vars[F::kSI_SharedShadowMapTexture];
    if (data.GetDirectionalShadowMapLights().mSharedTexture.get() != nullptr) {
      const CGraphicsTextureToken& texture = *data.GetDirectionalShadowMapLights().mSharedTexture;
      binder.BindTextureAndSampler(var, texture,
                                   *data.GetDirectionalShadowMapLights().mSharedSampler);
    } else {
      binder.BindTexture(var, *CGraphicsUtilCache::Get()->GetWhiteTexture());
    }
  }
}

static inline SDirectionalLightShadowMapData WithTexture(SDirectionalLightShadowMapData data,
                                                         const CGraphicsTextureToken& texture) {
  data.mTexture = NShadowMap::build_texture_handle(
      texture, *CGraphicsUtilCache::Get()->GetWhiteTexture()->GetDefaultSampler());
  return data;
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureDirectionalDynamicLights) {
  switch (option) {
  case kO_Yes:
    return MATERIAL_BIND {
      CShaderVariableBinder& b = binder.Binder();
      const auto* data = static_cast< const CDirectionalLightingMaterialData* >(
          material.GetComplexData(dataIds[0]));
      if (data == nullptr) {
        b.BindVector4i(vars[kSI_CountParams], CVector4i::skZeroVector);
        BindFirstItems(b, vars[kSI_Lights], rstl::vector< SCachedLight >(), skMaxLights);
        BindFirstItems(b, vars[kSI_ShadowMapLights], rstl::vector< SCachedLight >(),
                       skMaxShadowMapLights);
        BindFirstItems(b, vars[kSI_ShadowMapData],
                       rstl::vector< SDirectionalLightShadowMapData >(), skMaxShadowMapLights);
        BindDefaultTextures(b, vars);
        return true;
      }
      const CShaderVariable& countVar = vars[kSI_CountParams];
      const uint lights = data->GetDirectionalLights().mLights.size();
      const int shadowMapLights = data->GetDirectionalShadowMapLights().mLights.size();
      b.BindVector4i(countVar, CVector4i(lights < skMaxLights ? lights : skMaxLights,
                                         shadowMapLights != 0 ? skMaxShadowMapLights : 0, 0, 0));
      BindFirstItems(b, vars[kSI_Lights], data->GetDirectionalLights().mLights, skMaxLights);
      BindShadowMapLights(b, vars, *data);
      return true;
    };
  case kO_Yes_1_Unshadowed:
    return MATERIAL_BIND {
      CShaderVariableBinder& b = binder.Binder();
      const auto* data = static_cast< const CDirectionalLightingMaterialData* >(
          material.GetComplexData(dataIds[0]));
      if (data != nullptr && !data->GetDirectionalLights().mLights.empty()) {
        BindFirstItems(b, vars[kSI_Lights], data->GetDirectionalLights().mLights, 1);
      } else {
        const SCachedLight light = SCachedLight::BlackPointLight();
        b.BindMem32(vars[kSI_Lights], 0, &light, sizeof(light));
      }
      return true;
    };
  case kO_Yes_1_ShadowMapped:
    return MATERIAL_BIND {
      CShaderVariableBinder& b = binder.Binder();
      const auto* data = static_cast< const CDirectionalLightingMaterialData* >(
          material.GetComplexData(dataIds[0]));
      if (data != nullptr && !data->GetDirectionalShadowMapLights().mLights.empty()) {
        BindShadowMapLights(b, vars, *data);
      } else {
        const SCachedLight light = SCachedLight::BlackPointLight();
        const SDirectionalLightShadowMapData shadow =
            WithTexture(SDirectionalLightShadowMapData(),
                        *CGraphicsUtilCache::Get()->GetWhiteTexture());
        b.BindMem32(vars[kSI_ShadowMapLights], 0, &light, sizeof(light));
        b.BindMem32(vars[kSI_ShadowMapData], 0, &shadow, sizeof(shadow));
        BindDefaultTextures(b, vars);
      }
      return true;
    };
  default:
    return nullptr;
  }
}

template class TFeatureDefinitionBase< CFeatureDirectionalDynamicLights >;

} // namespace NMaterialFeatures

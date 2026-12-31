#include "Kyoto/Graphics/NShadowMap.hpp"
#include "Kyoto/Materials/CShadowMaterialData.hpp"
#include "Kyoto/Materials/FeatureBinding.hpp"
#include "Kyoto/Math/CVector2f.hpp"

namespace NMaterialFeatures {

int CFeatureDynamicShadows::SelectOption(const CMaterialInstance& material,
                                         const TFeatureDataIds& dataIds,
                                         const uint& available) const {
  const auto* data = static_cast< const CShadowMaterialData* >(material.GetComplexData(dataIds[0]));
  if (data == nullptr) {
    return SelectNone(available);
  }
  switch (data->GetShadowMode()) {
  case CShadowMaterialData::kSM_SpotLight_GoboMap: {
    const auto* gobo = static_cast< const CShadowMaterialData_SpotLight_GoboMap* >(data);
    if (gobo->GetData().mRadialTransform.valid() &&
        IsAvailable(available, kO_SpotLight_GoboMap_RadialTransform)) {
      return kO_SpotLight_GoboMap_RadialTransform;
    }
    if (IsAvailable(available, kO_SpotLight_GoboMap)) {
      return kO_SpotLight_GoboMap;
    }
    break;
  }
  case CShadowMaterialData::kSM_SpotLight_ShadowMap:
    if (IsAvailable(available, kO_SpotLight_ShadowMap)) {
      return kO_SpotLight_ShadowMap;
    }
    break;
  case CShadowMaterialData::kSM_PointLight_GoboMap:
    if (IsAvailable(available, kO_PointLight_GoboMap)) {
      return kO_PointLight_GoboMap;
    }
    break;
  case CShadowMaterialData::kSM_PointLight_ShadowMap:
    if (IsAvailable(available, kO_PointLight_ShadowMap)) {
      return kO_PointLight_ShadowMap;
    }
    break;
  case CShadowMaterialData::kSM_DirectionalLight_GoboMap:
    if (IsAvailable(available, kO_DirectionalLight_GoboMap)) {
      return kO_DirectionalLight_GoboMap;
    }
    break;
  case CShadowMaterialData::kSM_DirectionalLight_ShadowMap:
    if (IsAvailable(available, kO_DirectionalLight_ShadowMap)) {
      return kO_DirectionalLight_ShadowMap;
    }
    break;
  }
  return SelectNone(available);
}

// What all shadow maps have.
template < typename TData >
static inline void BindShadowMap(CShaderVariableBinder& binder,
                                 const rstl::memory_array< const CShaderVariable >& vars,
                                 const TData& data, const uint& bindingFlags) {
  typedef CFeatureDynamicShadows F;
  const CColor4f& color = data.mShadowColor;
  binder.BindVector4f(vars[F::kSI_ShadowColor], CVector4f(color.GetRed(), color.GetGreen(),
                                                          color.GetBlue(), color.GetAlpha()));
  if (!IsAvailable(bindingFlags, F::kBF_IgnoreShadowMapTextureSizeParams)) {
    binder.BindVector4f(vars[F::kSI_ShadowMapTextureSizeParams],
                        NTextureUtil::build_texture_size_params(*data.mTexture));
  }
  binder.BindTextureAndSampler(vars[F::kSI_ShadowMapTexture], *data.mTexture, *data.mSampler);
}

template < typename TData >
static inline void BindGoboMap(CShaderVariableBinder& binder,
                               const rstl::memory_array< const CShaderVariable >& vars,
                               const TData& data) {
  const CGraphicsTextureToken* texture = data.mTexture;
  binder.BindMatrix4f(vars[CFeatureDynamicShadows::kSI_ViewToGoboMap], data.mViewToGoboMap);
  binder.BindTexture(vars[CFeatureDynamicShadows::kSI_GoboMapTexture], *texture);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureDynamicShadows) {
  switch (option) {
  case kO_SpotLight_GoboMap:
  case kO_SpotLight_GoboMap_RadialTransform:
    return MATERIAL_BIND {
      const auto* shadow = static_cast< const CShadowMaterialData_SpotLight_GoboMap* >(
          material.GetComplexData(dataIds[0]));
      if (shadow == nullptr) {
        return false;
      }
      const SShadowMaterialData_SpotLight_GoboMap& data = shadow->GetData();
      BindGoboMap(binder.Binder(), vars, data);
      if (data.mRadialTransform.valid()) {
        binder.Binder().BindMem32(vars[kSI_GoboMapRadialTransform], 0, &*data.mRadialTransform,
                                  sizeof(SShadowGoboRadialTransformData));
      }
      return true;
    };
  case kO_SpotLight_ShadowMap:
    return MATERIAL_BIND {
      const auto* shadow = static_cast< const CShadowMaterialData_SpotLight_ShadowMap* >(
          material.GetComplexData(dataIds[0]));
      if (shadow == nullptr) {
        return false;
      }
      const SShadowMaterialData_SpotLight_ShadowMap& data = shadow->GetData();
      binder.Binder().BindMatrix4f(vars[kSI_ViewToShadowMap], data.mViewToShadowMap);
      BindShadowMap(binder.Binder(), vars, data, bindingFlags);
      return true;
    };
  case kO_PointLight_GoboMap:
    return MATERIAL_BIND {
      const auto* shadow = static_cast< const CShadowMaterialData_PointLight_GoboMap* >(
          material.GetComplexData(dataIds[0]));
      if (shadow == nullptr) {
        return false;
      }
      BindGoboMap(binder.Binder(), vars, shadow->GetData());
      return true;
    };
  case kO_PointLight_ShadowMap:
    return MATERIAL_BIND {
      const auto* shadow = static_cast< const CShadowMaterialData_PointLight_ShadowMap* >(
          material.GetComplexData(dataIds[0]));
      if (shadow == nullptr) {
        return false;
      }
      const SShadowMaterialData_PointLight_ShadowMap& data = shadow->GetData();
      binder.Binder().BindMatrix4f(vars[kSI_ViewToLight], data.mViewToLight);
      binder.Binder().BindVector4f(vars[kSI_ShadowMapProjParams],
                                   NShadowMap::build_point_light_shadow_proj_params(data));
      BindShadowMap(binder.Binder(), vars, data, bindingFlags);
      return true;
    };
  case kO_DirectionalLight_GoboMap:
    return MATERIAL_BIND {
      const auto* shadow = static_cast< const CShadowMaterialData_DirectionalLight_GoboMap* >(
          material.GetComplexData(dataIds[0]));
      if (shadow == nullptr) {
        return false;
      }
      BindGoboMap(binder.Binder(), vars, shadow->GetData());
      return true;
    };
  case kO_DirectionalLight_ShadowMap:
    return MATERIAL_BIND {
      static constexpr int kMaxCascades = 4;
      static constexpr float kNever = 1.0e12f;
      const auto* shadow = static_cast< const CShadowMaterialData_DirectionalLight_ShadowMap* >(
          material.GetComplexData(dataIds[0]));
      if (shadow == nullptr) {
        return false;
      }
      const SShadowMaterialData_DirectionalLight_ShadowMap& data = shadow->GetData();
      const auto& cascades = data.mCascades;
      float ranges[kMaxCascades] = {kNever, kNever, kNever, kNever};
      for (int i = 0; i < cascades.size() && i < kMaxCascades; ++i) {
        ranges[i] = cascades[i].mRangeEnd;
      }
      binder.Binder().BindVector4f(vars[kSI_ShadowCascadeRanges],
                                   CVector4f(ranges[0], ranges[1], ranges[2], ranges[3]));
      const int count = cascades.size();
      for (int i = 0; i < kMaxCascades; ++i) {
        binder.Binder().BindMatrix4f(vars[kSI_ViewToCascadeShadowMap0 + i],
                                     i < count ? cascades[i].mViewToShadowMap
                                               : CMatrix4f::skIdentity);
      }
      // It fades out over the last fifth.
      const float range = cascades.empty() ? 0.0f : cascades.back().mRangeEnd;
      binder.Binder().BindVector2f(vars[kSI_ShadowDecayRange], CVector2f(0.8f * range, range));
      BindShadowMap(binder.Binder(), vars, data, bindingFlags);
      return true;
    };
  default:
    return nullptr;
  }
}

template class TFeatureDefinitionBase< CFeatureDynamicShadows >;

} // namespace NMaterialFeatures

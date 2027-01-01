#include "Kyoto/Materials/FeatureBinding.hpp"

#include "Kyoto/Materials/CBakedLightingProbeTextureMaterialData.hpp"

namespace NMaterialFeatures {

typedef CBakedLightingProbeTextureMaterialData TData;

CFeatureBakedLightingProbeTexture::CFeatureBakedLightingProbeTexture() {}

int CFeatureBakedLightingProbeTexture::SelectOption(const CMaterialInstance& material,
                                                    const TFeatureDataIds& dataIds,
                                                    const uint& available) const {
  const auto* data = static_cast< const TData* >(material.GetComplexData(dataIds[0]));
  if (data == nullptr || data->GetTexture(TData::kT_Ambient) == nullptr) {
    return SelectNone(available);
  }
  if (data->GetTexture(TData::kT_RangeRGB) != nullptr &&
      data->GetTexture(TData::kT_ExponentRGB) != nullptr &&
      data->GetTexture(TData::kT_GradientDirR) != nullptr &&
      data->GetTexture(TData::kT_GradientDirG) != nullptr &&
      data->GetTexture(TData::kT_GradientDirB) != nullptr && IsAvailable(available, kO_Yes)) {
    return kO_Yes;
  }
  return IsAvailable(available, kO_Yes_AmbientOnly) ? kO_Yes_AmbientOnly : SelectNone(available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureBakedLightingProbeTexture) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const auto* data = static_cast< const TData* >(material.GetComplexData(dataIds[0]));
      if (data == nullptr) {
        return true; // nothing to bind
      }
      if (!IsAvailable(bindingFlags, kBF_IgnoreTransform)) {
        binder.Binder().BindMem32(vars[kSI_ViewToTextureTransform], 0, &data->GetViewToTexture(),
                                  sizeof(CTransform4f));
        binder.Binder().BindMem32(vars[kSI_ViewToProbeSpaceInverseTranspose], 0,
                                  &data->GetViewToProbeSpaceInverseTranspose(),
                                  sizeof(CTransform4f));
      }
      binder.Binder().BindTexture(vars[kSI_Texture_MidpointRGB],
                                  *data->GetTexture(TData::kT_Ambient));
      binder.Binder().BindTexture(vars[kSI_Texture_RangeRGB],
                                  *data->GetTexture(TData::kT_RangeRGB));
      binder.Binder().BindTexture(vars[kSI_Texture_ExponentRGB],
                                  *data->GetTexture(TData::kT_ExponentRGB));
      binder.Binder().BindTexture(vars[kSI_Texture_GradientDirR],
                                  *data->GetTexture(TData::kT_GradientDirR));
      binder.Binder().BindTexture(vars[kSI_Texture_GradientDirG],
                                  *data->GetTexture(TData::kT_GradientDirG));
      binder.Binder().BindTexture(vars[kSI_Texture_GradientDirB],
                                  *data->GetTexture(TData::kT_GradientDirB));
      return true;
    };
  }
  if (option == kO_Yes_AmbientOnly) {
    return MATERIAL_BIND {
      const auto* data = static_cast< const TData* >(material.GetComplexData(dataIds[0]));
      if (data == nullptr) {
        return true; // nothing to bind
      }
      binder.Binder().BindMem32(vars[kSI_ViewToTextureTransform], 0, &data->GetViewToTexture(),
                                sizeof(CTransform4f));
      binder.Binder().BindTexture(vars[kSI_Texture_Ambient], *data->GetTexture(TData::kT_Ambient));
      return true;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureBakedLightingProbeTexture >;

} // namespace NMaterialFeatures

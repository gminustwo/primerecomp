#include "Kyoto/Materials/FeatureBinding.hpp"
#include "Kyoto/Materials/CFogVolumeMaterialData.hpp"

namespace NMaterialFeatures {

int CFeatureFogVolume::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  const EMaterialDataId id = dataIds[0];
  return SelectYesIf(HasData(material, id) && is_complex_material_data_id(id), available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureFogVolume) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const auto* data = static_cast< const CFogVolumeMaterialData* >(material.GetComplexData(dataIds[0]));
      if (data == nullptr) {
        return false;
      }
      binder.Binder().BindVector4f(vars[kSI_DensityScale], data->GetDensityScale());
      binder.Binder().BindVector4f(vars[kSI_DensityOffset], data->GetDensityOffset());
      binder.Binder().BindMatrix4f(vars[kSI_ViewToModel], data->GetViewToModel());
      const CMaterialTextureData* texture = data->GetDensityTexture();
      if (texture == nullptr) {
        return false;
      }
      return BindTextureData(binder.Binder(), vars[kSI_DensityTexture], texture);
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureFogVolume >;

} // namespace NMaterialFeatures

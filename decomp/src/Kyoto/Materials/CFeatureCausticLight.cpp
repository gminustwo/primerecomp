#include "Kyoto/Materials/FeatureBinding.hpp"
#include "Kyoto/Materials/CCausticMaterialData.hpp"

namespace NMaterialFeatures {

int CFeatureCausticLight::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  const EMaterialDataId id = dataIds[0];
  return SelectYesIf(HasData(material, id) && is_complex_material_data_id(id), available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureCausticLight) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const auto* data = static_cast< const CCausticMaterialData* >(material.GetComplexData(dataIds[0]));
      if (data == nullptr) {
        return false;
      }
      const SCausticDataPOD& pod = data->GetCausticData();
      binder.Binder().BindMem32(vars[kSI_Data], 0, &pod, sizeof(pod));
      return BindTextureData(binder.Binder(), vars[kSI_Texture], data->GetTextureData());
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureCausticLight >;

} // namespace NMaterialFeatures

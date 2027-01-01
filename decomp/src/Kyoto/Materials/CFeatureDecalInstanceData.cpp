#include "Kyoto/Materials/FeatureBinding.hpp"
#include "Kyoto/Materials/CDecalInstanceMaterialData.hpp"

namespace NMaterialFeatures {

int CFeatureDecalInstanceData::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  const EMaterialDataId id = dataIds[0];
  return SelectYesIf(HasData(material, id) && is_complex_material_data_id(id), available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureDecalInstanceData) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const auto* data = static_cast< const CDecalInstanceMaterialData* >(material.GetComplexData(dataIds[0]));
      if (data == nullptr) {
        return false;
      }
      if (data->GetInstanceCount() != 0) {
        binder.Binder().BindMem32(vars[kSI_DecalInstanceData], 0, data->GetInstances(),
                                  data->GetInstanceCount() * sizeof(SDecalInstanceDataPOD));
      }
      return true;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureDecalInstanceData >;

} // namespace NMaterialFeatures

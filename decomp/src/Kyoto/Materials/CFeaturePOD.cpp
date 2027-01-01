#include "Kyoto/Materials/FeatureBinding.hpp"

namespace NMaterialFeatures {

int CFeaturePOD::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  const EMaterialDataId id = dataIds[0];
  return SelectYesIf(HasData(material, id) && is_complex_material_data_id(id), available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeaturePOD) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const auto* data = static_cast< const CPODMaterialData* >(material.GetComplexData(dataIds[0]));
      if (data == nullptr) {
        return false;
      }
      const CShaderVariable& var = vars[0];
      const void* memory = data->GetData();
      binder.Binder().BindMem32(var, 0, memory, data->GetDataLength());
      return true;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeaturePOD >;

} // namespace NMaterialFeatures

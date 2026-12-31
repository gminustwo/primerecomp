#include "Kyoto/Materials/FeatureBinding.hpp"

namespace NMaterialFeatures {

int CFeatureFloat1::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  const EMaterialDataId id = dataIds[0];
  return SelectYesIf(HasData(material, id) && is_float_material_data_id(id), available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureFloat1) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const CShaderVariable& var = vars[0];
      if (const auto* value = material.GetScalar(dataIds[0])) {
        binder.Binder().BindReal32(var, *value);
        return true;
      }
      return false;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureFloat1 >;

} // namespace NMaterialFeatures

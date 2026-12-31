#include "Kyoto/Materials/FeatureBinding.hpp"

namespace NMaterialFeatures {

int CFeatureInt4::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  const EMaterialDataId id = dataIds[0];
  return SelectYesIf(HasData(material, id) && is_int4_material_data_id(id), available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureInt4) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const CShaderVariable& var = vars[0];
      if (const auto* value = material.GetInt4(dataIds[0])) {
        binder.Binder().BindVector4i(var, *value);
        return true;
      }
      return false;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureInt4 >;

} // namespace NMaterialFeatures

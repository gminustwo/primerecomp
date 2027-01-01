#include "Kyoto/Materials/FeatureBinding.hpp"

namespace NMaterialFeatures {

int CFeatureFloat4x4::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  const EMaterialDataId id = dataIds[0];
  return SelectYesIf(HasData(material, id) && is_float4x4_material_data_id(id), available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureFloat4x4) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const CShaderVariable& var = vars[0];
      if (const auto* value = material.GetMatrix4(dataIds[0])) {
        binder.Binder().BindMatrix4f(var, *value);
        return true;
      }
      return false;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureFloat4x4 >;

} // namespace NMaterialFeatures

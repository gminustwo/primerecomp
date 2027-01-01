#include "Kyoto/Materials/FeatureBinding.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"

namespace NMaterialFeatures {

int CFeatureFloat4::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  const EMaterialDataId id = dataIds[0];
  return SelectYesIf(HasData(material, id) && is_float4_material_data_id(id), available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureFloat4) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const CShaderVariable& var = vars[0];
      if (const auto* value = material.GetColor(dataIds[0])) {
        binder.Binder().BindVector4f(var, CVector4f(value->GetRed(), value->GetGreen(), value->GetBlue(), value->GetAlpha()));
        return true;
      }
      return false;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureFloat4 >;

} // namespace NMaterialFeatures

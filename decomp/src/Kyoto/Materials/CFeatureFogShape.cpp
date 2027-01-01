#include "Kyoto/Materials/FeatureBinding.hpp"
#include "Kyoto/Materials/CFogShapeMaterialData.hpp"

namespace NMaterialFeatures {

int CFeatureFogShape::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  const EMaterialDataId id = dataIds[0];
  return SelectYesIf(HasData(material, id) && is_complex_material_data_id(id), available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureFogShape) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const auto* data = static_cast< const CFogShapeMaterialData* >(material.GetComplexData(dataIds[0]));
      if (data == nullptr) {
        return false;
      }
      binder.Binder().BindTexture(vars[kSI_DepthDensityRamp], *data->GetDepthDensityRampTexture());
      binder.Binder().BindTexture(vars[kSI_ColorRamp], *data->GetColorRampTexture());
      binder.Binder().BindVector4f(vars[kSI_FogParams], data->GetFogParams());
      binder.Binder().BindVector4f(vars[kSI_ColorRampParams], data->GetColorRampParams());
      return true;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureFogShape >;

} // namespace NMaterialFeatures

#include "Kyoto/Materials/FeatureBinding.hpp"
#include "Kyoto/Materials/CVolumetricFogMaterialData.hpp"

namespace NMaterialFeatures {

int CFeatureVolumetricFog::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  const EMaterialDataId id = dataIds[0];
  return SelectYesIf(HasData(material, id) && is_complex_material_data_id(id), available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureVolumetricFog) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const auto* data = static_cast< const CVolumetricFogMaterialData* >(material.GetComplexData(dataIds[0]));
      if (data == nullptr || data->GetTexture() == nullptr) {
        return false;
      }
      binder.Binder().BindVector4f(vars[kSI_FogParams], CVector4f(data->GetFogParams()));
      binder.Binder().BindTexture(vars[kSI_FogValues], *data->GetTexture());
      return true;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureVolumetricFog >;

} // namespace NMaterialFeatures

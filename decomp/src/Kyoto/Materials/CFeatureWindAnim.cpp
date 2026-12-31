#include "Kyoto/Materials/FeatureBinding.hpp"
#include "Kyoto/Materials/CWindAnimMaterialData.hpp"

namespace NMaterialFeatures {

int CFeatureWindAnim::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  const EMaterialDataId id = dataIds[0];
  return SelectYesIf(HasData(material, id) && is_complex_material_data_id(id), available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureWindAnim) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const auto* data = static_cast< const CWindAnimMaterialData* >(material.GetComplexData(dataIds[0]));
      if (data == nullptr) {
        return false;
      }
      const SWindDataPOD& wind = data->GetWindAnimData();
      binder.Binder().BindMem32(vars[kSI_WindAnimData], 0, &wind, sizeof(wind));
      return true;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureWindAnim >;

} // namespace NMaterialFeatures

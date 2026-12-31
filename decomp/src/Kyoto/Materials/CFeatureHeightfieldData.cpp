#include "Kyoto/Materials/FeatureBinding.hpp"
#include "Kyoto/Materials/CHeightfieldMaterialData.hpp"
namespace NMaterialFeatures {

int CFeatureHeightfieldData::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  const EMaterialDataId id = dataIds[0];
  return SelectYesOrDefault(HasData(material, id) && is_complex_material_data_id(id), available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureHeightfieldData) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const auto* data = static_cast< const CHeightfieldMaterialData* >(material.GetComplexData(dataIds[0]));
      if (data != nullptr) {
        const SHeightfieldDataPOD& heightfield = data->GetHeightfieldData();
        binder.Binder().BindMem32(vars[kSI_HeightfieldData], 0, &heightfield, sizeof(heightfield));
      } else {
        const CShaderVariable& var = vars[kSI_HeightfieldData];
        const SHeightfieldDataPOD heightfield;
        binder.Binder().BindMem32(var, 0, &heightfield, sizeof(heightfield));
      }
      return true;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureHeightfieldData >;

} // namespace NMaterialFeatures

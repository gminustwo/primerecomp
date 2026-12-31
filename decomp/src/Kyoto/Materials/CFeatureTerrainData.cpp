#include "Kyoto/Materials/FeatureBinding.hpp"
#include "Kyoto/Materials/CTerrainMaterialData.hpp"
namespace NMaterialFeatures {

int CFeatureTerrainData::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  const EMaterialDataId id = dataIds[0];
  return SelectYesOrDefault(HasData(material, id) && is_complex_material_data_id(id), available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureTerrainData) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const auto* data = static_cast< const CTerrainMaterialData* >(material.GetComplexData(dataIds[0]));
      if (data != nullptr) {
        const STerrainDataPOD& terrain = data->GetTerrainData();
        binder.Binder().BindMem32(vars[kSI_TerrainData], 0, &terrain, sizeof(terrain));
      } else {
        const CShaderVariable& var = vars[kSI_TerrainData];
        const STerrainDataPOD terrain;
        binder.Binder().BindMem32(var, 0, &terrain, sizeof(terrain));
      }
      return true;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureTerrainData >;

} // namespace NMaterialFeatures

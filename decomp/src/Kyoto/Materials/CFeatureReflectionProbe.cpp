#include "Kyoto/Materials/FeatureBinding.hpp"
#include "Kyoto/Materials/CReflectionProbeMaterialData.hpp"

namespace NMaterialFeatures {

int CFeatureReflectionProbe::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  const EMaterialDataId id = dataIds[0];
  return SelectYesIf(HasData(material, id) && is_complex_material_data_id(id), available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureReflectionProbe) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const auto* data = static_cast< const CReflectionProbeMaterialData* >(material.GetComplexData(dataIds[0]));
      if (data == nullptr) {
        return false;
      }
      const SReflectionProbeDataPOD& params = data->GetParams();
      binder.Binder().BindTexture(vars[kSI_BRDF], *data->GetBRDFTexture());
      binder.Binder().BindMem32(vars[kSI_Params], 0, &params, sizeof(params));
      return true;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureReflectionProbe >;

} // namespace NMaterialFeatures

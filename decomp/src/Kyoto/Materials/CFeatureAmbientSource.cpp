#include "Kyoto/Materials/FeatureBinding.hpp"
#include "Kyoto/Materials/CAmbientSourceMaterialData.hpp"
namespace NMaterialFeatures {

int CFeatureAmbientSource::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  const EMaterialDataId id = dataIds[0];
  return SelectYesOrDefault(HasData(material, id) && is_complex_material_data_id(id), available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureAmbientSource) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const auto* data = static_cast< const CAmbientSourceMaterialData* >(material.GetComplexData(dataIds[0]));
      if (data != nullptr) {
        const NAmbientLighting::SFlatAmbientSourcePOD& ambient =
            data->GetAmbientSource().GetFlatPodData();
        binder.Binder().BindMem32(vars[kSI_AmbientSource], 0, &ambient, sizeof(ambient));
      } else {
        const CShaderVariable& var = vars[kSI_AmbientSource];
        const NAmbientLighting::SFlatAmbientSourcePOD ambient;
        binder.Binder().BindMem32(var, 0, &ambient, sizeof(ambient));
      }
      return true;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureAmbientSource >;

} // namespace NMaterialFeatures

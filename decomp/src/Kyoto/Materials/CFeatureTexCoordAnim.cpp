#include "Kyoto/Materials/FeatureBinding.hpp"
#include "Kyoto/Materials/CAnimatedUVMaterialData.hpp"
namespace NMaterialFeatures {

int CFeatureTexCoordAnim::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  const EMaterialDataId id = dataIds[0];
  if (HasData(material, id) && is_complex_material_data_id(id)) {
    const auto isSimple = [&material, id] {
      return static_cast< const CAnimatedUVMaterialData* >(material.GetComplexData(id))
                 ->GetMode() == CAnimatedUVMaterialData::kM_SimpleTransU;
    };
    if (IsAvailable(available, kO_Yes) && !isSimple()) {
      return kO_Yes;
    }
    if (IsAvailable(available, kO_Yes_UniformSimpleTransU) && isSimple()) {
      return kO_Yes_UniformSimpleTransU;
    }
    if (IsAvailable(available, kO_Yes_InstancedSimpleTransU) && isSimple()) {
      return kO_Yes_InstancedSimpleTransU;
    }
  }
  return SelectNone(available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureTexCoordAnim) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const auto* data = static_cast< const CAnimatedUVMaterialData* >(material.GetComplexData(dataIds[0]));
      if (data == nullptr) {
        return false;
      }
      const int count = (bindingFlags >> kBF_AsMultiTexCoord) & 1 ? CAnimatedUVMaterialData::kTransforms : 1;
      for (int i = 0; i < count; ++i) {
        binder.Binder().BindMem32(vars[kSI_TexCoordTransform], i * sizeof(SAnimUvTransform),
                                  &data->GetTransform(i), sizeof(SAnimUvTransform));
      }
      return true;
    };
  }
  if (option == kO_Yes_UniformSimpleTransU) {
    return MATERIAL_BIND {
      const auto* data = static_cast< const CAnimatedUVMaterialData* >(material.GetComplexData(dataIds[0]));
      if (data == nullptr) {
        return false;
      }
      binder.Binder().BindReal32(vars[kSI_TexCoordTransU], data->GetTransform(0).GetUTranslation());
      return true;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureTexCoordAnim >;

} // namespace NMaterialFeatures

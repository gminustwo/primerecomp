#include "Kyoto/Materials/FeatureBinding.hpp"

namespace NMaterialFeatures {

int CFeatureMutableTexture::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  const EMaterialDataId id = dataIds[0];
  return HasData(material, id) && is_texture_material_data_id(id) && IsAvailable(available, 1) &&
                 material.GetTextureData(id) != nullptr
             ? 1
             : SelectNone(available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureMutableTexture) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const CMaterialTextureData* data = material.GetTextureData(dataIds[0]);
      if (data == nullptr) {
        return false;
      }
      const CShaderVariable& var = vars[kSI_Value];
      const CGraphicsTextureToken* texture = data->GetTexture();
      if (texture == nullptr) {
        return false;
      }
      binder.Binder().BindMutableTexture(var, *texture);
      return true;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureMutableTexture >;

} // namespace NMaterialFeatures

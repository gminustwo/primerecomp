#include "Kyoto/Materials/FeatureBinding.hpp"
#include "Kyoto/Materials/CSimpleShadowMaterialData.hpp"
namespace NMaterialFeatures {

int CFeatureSimpleShadowClipBounds::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  return SelectYesIf(HasData(material, dataIds[0]), available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureSimpleShadowClipBounds) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const auto* data = static_cast< const CSimpleShadowMaterialData* >(material.GetComplexData(dataIds[0]));
      if (data == nullptr) {
        return false;
      }
      const CVector4f& vertices = data->GetVertexClipBounds();
      const CVector4f& texCoords = data->GetTexcoordClipBounds();
      binder.Binder().BindVector4f(vars[kSI_PositionBounds], vertices);
      binder.Binder().BindVector4f(vars[kSI_TexCoordBounds], texCoords);
      return true;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureSimpleShadowClipBounds >;

} // namespace NMaterialFeatures

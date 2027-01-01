#include "Kyoto/Materials/FeatureBinding.hpp"
#include "Kyoto/Materials/CDepthFxMaterialData.hpp"
namespace NMaterialFeatures {

int CFeatureDepthFX::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  const EMaterialDataId node = dataIds[kDI_NodeId];
  const EMaterialDataId scene = dataIds[kDI_SceneId];
  const bool hasNode = HasData(material, node) && is_complex_material_data_id(node);
  const bool hasScene = HasData(material, scene) && is_complex_material_data_id(scene);
  return SelectYesIf(hasNode && hasScene, available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureDepthFX) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const EMaterialDataId sceneId = dataIds[kDI_SceneId];
      const auto* node =
          static_cast< const CDepthFxNodeMaterialData* >(material.GetComplexData(dataIds[kDI_NodeId]));
      const auto* scene =
          static_cast< const CDepthFxSceneMaterialData* >(material.GetComplexData(sceneId));
      if (node == nullptr || scene == nullptr) {
        return false;
      }
      binder.Binder().BindTexture(vars[kSI_ColorDensityMap], *scene->GetColorDensityMap());
      binder.Binder().BindTexture(vars[kSI_DepthMap], *scene->GetDepthMap());
      binder.Binder().BindTexture(vars[kSI_DepthDensityRamp], *node->GetDepthDensityRamp());
      binder.Binder().BindVector4f(vars[kSI_FogParams], node->GetFogParams());
      return true;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureDepthFX >;

} // namespace NMaterialFeatures

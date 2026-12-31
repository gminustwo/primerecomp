#include "Kyoto/Materials/FeatureBinding.hpp"
#include "Kyoto/Materials/CClusteredCullMaterialData.hpp"
namespace NMaterialFeatures {

int CFeatureClusteredCull::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  const auto* data =
      static_cast< const CClusteredCullMaterialData* >(material.GetComplexData(dataIds[0]));
  if (data == nullptr || data->GetMode() != CClusteredCullMaterialData::kM_Raster) {
    return -1;
  }
  switch (data->GetChannelCount()) {
  case 1:
    return IsAvailable(available, kO_1Channel_Raster) ? kO_1Channel_Raster : -1;
  case 2:
    return IsAvailable(available, kO_2Channel_Raster) ? kO_2Channel_Raster : -1;
  default:
    return -1;
  }
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureClusteredCull) {
  return MATERIAL_BIND {
    const auto* data = static_cast< const CClusteredCullMaterialData* >(material.GetComplexData(dataIds[0]));
    if (data == nullptr) {
      return false;
    }
    binder.Binder().BindVector4i(vars[kSI_Params], data->GetParams());
    BindItems(binder.Binder(), vars[kSI_CullPlanesX], data->GetCullPlanesX());
    BindItems(binder.Binder(), vars[kSI_CullPlanesY], data->GetCullPlanesY());
    BindItems(binder.Binder(), vars[kSI_CullPlanesZ], data->GetCullPlanesZ());
    if (option == kO_2Channel_Raster) {
      BindItems(binder.Binder(), vars[kSI_LightSpheres0], data->GetLightSpheres(0));
      BindItems(binder.Binder(), vars[kSI_LightSpheres1], data->GetLightSpheres(1));
    } else if (option == kO_1Channel_Raster) {
      BindItems(binder.Binder(), vars[kSI_LightSpheres0], data->GetLightSpheres(0));
    }
    return true;
  };
}

template class TFeatureDefinitionBase< CFeatureClusteredCull >;

} // namespace NMaterialFeatures

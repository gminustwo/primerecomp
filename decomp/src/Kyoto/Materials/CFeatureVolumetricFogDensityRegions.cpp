#include "Kyoto/Materials/FeatureBinding.hpp"

#include "Kyoto/Materials/SFogDensityRegionParams.hpp"
#include "Kyoto/Materials/TPODMaterialData.hpp"

namespace NMaterialFeatures {

typedef rstl::vector< SFogDensityRegionParams > TRegions;

static constexpr int kMaxRegions = 8;

SFogDensityRegionParams::SFogDensityRegionParams()
: mTransform(CTransform4f::skIdentity)
, x30_(CVector4f::skZeroVector)
, x40_(CVector4f::skZeroVector)
, x50_(CVector4f::skZeroVector) {}

int CFeatureVolumetricFogDensityRegions::SelectOption(const CMaterialInstance& material,
                                                      const TFeatureDataIds& dataIds,
                                                      const uint& available) const {
  const auto* data = static_cast< const TPODMaterialData< TRegions >* >(
      material.GetComplexData(dataIds[kDI_Params]));
  if (data != nullptr) {
    const int count = data->Get().size();
    for (int option = count < kMaxRegions ? count : kMaxRegions; option >= 0; --option) {
      if (IsAvailable(available, option)) {
        return option;
      }
    }
  }
  return -1;
}

static const int skDensityMaps[kMaxRegions] = {
    CFeatureVolumetricFogDensityRegions::kDI_DensityMap0,
    CFeatureVolumetricFogDensityRegions::kDI_DensityMap1,
    CFeatureVolumetricFogDensityRegions::kDI_DensityMap2,
    CFeatureVolumetricFogDensityRegions::kDI_DensityMap3,
    CFeatureVolumetricFogDensityRegions::kDI_DensityMap4,
    CFeatureVolumetricFogDensityRegions::kDI_DensityMap5,
    CFeatureVolumetricFogDensityRegions::kDI_DensityMap6,
    CFeatureVolumetricFogDensityRegions::kDI_DensityMap7,
};

MATERIAL_FEATURE_BIND_FUNC(CFeatureVolumetricFogDensityRegions) {
  if (option < kO_1Regions || option > kO_8Regions) {
    return nullptr;
  }
  return MATERIAL_BIND {
    if (option == kO_0Regions) {
      return true;
    }
    if (const auto* data = static_cast< const TPODMaterialData< TRegions >* >(
            material.GetComplexData(dataIds[kDI_Params]))) {
      const uint count = data->Get().size();
      BindItems(binder.Binder(), vars[kSI_Params], data->Get().data(),
                count < option ? count : option, sizeof(SFogDensityRegionParams));
    }
    bool result = true;
    for (uint i = 0; i < option; ++i) {
      const int map = skDensityMaps[i];
      const CShaderVariable& var = vars[map];
      const CMaterialTextureData* texture = material.GetTextureData(dataIds[map]);
      result &= texture != nullptr && BindTextureData(binder.Binder(), var, texture);
    }
    return result;
  };
}

template class TFeatureDefinitionBase< CFeatureVolumetricFogDensityRegions >;

} // namespace NMaterialFeatures

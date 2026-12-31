#include "Kyoto/Materials/FeatureBinding.hpp"

#include "Kyoto/Materials/CLightMaterialData.hpp"

namespace NMaterialFeatures {

static const CLightMaterialData::SCachedLight sBlackLight =
    CLightMaterialData::SCachedLight::BlackPointLight();

int CFeatureDynamicLights::SelectOption(const CMaterialInstance& material,
                                        const TFeatureDataIds& dataIds,
                                        const uint& available) const {
  const auto* data = static_cast< const CLightMaterialData* >(material.GetComplexData(dataIds[0]));
  const int count = data != nullptr ? data->GetLightCount() : 0;
  if (count == 0) {
    return SelectNone(available);
  }
  if (count > 4 && IsAvailable(available, kO_8)) {
    return kO_8;
  }
  if (count > 2 && IsAvailable(available, kO_4)) {
    return kO_4;
  }
  if (count > 1 && IsAvailable(available, kO_2)) {
    return kO_2;
  }
  for (int option = kO_1; option <= kO_8; ++option) {
    if (IsAvailable(available, option)) {
      return option;
    }
  }
  return SelectNone(available);
}

bool CFeatureDynamicLights::BindLightMaterialData(
    CFeatureOptionVariableBinder& binder, const rstl::memory_array< const CShaderVariable >& vars,
    EOption option, const CLightMaterialData& data) {
  int room;
  switch (option) {
  case kO_1:
    room = 1;
    break;
  case kO_2:
    room = 2;
    break;
  case kO_4:
    room = 4;
    break;
  case kO_8:
    room = 8;
    break;
  default:
    return true;
  }
  const int count = data.GetLightCount();
  for (int i = 0; i < room; ++i) {
    const CLightMaterialData::SCachedLight& light =
        i < count ? data.GetLights()[i] : sBlackLight;
    binder.Binder().BindMem32(vars[kSI_LightData], i * sizeof(light), &light, sizeof(light));
  }
  return true;
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureDynamicLights) {
  if (option >= kO_1 && option <= kO_8) {
    return MATERIAL_BIND {
      const auto* data =
          static_cast< const CLightMaterialData* >(material.GetComplexData(dataIds[0]));
      if (data == nullptr) {
        return false;
      }
      return BindLightMaterialData(binder, vars, EOption(option), *data);
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureDynamicLights >;

} // namespace NMaterialFeatures

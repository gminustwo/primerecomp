#include "Kyoto/Materials/FeatureBinding.hpp"

namespace NMaterialFeatures {

int CFeatureId32::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  const int* value = material.GetInt(dataIds[0]);
  return value != nullptr && uint(*value) <= 31 && IsAvailable(available, *value) ? *value : -1;
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureId32) {
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureId32 >;

} // namespace NMaterialFeatures

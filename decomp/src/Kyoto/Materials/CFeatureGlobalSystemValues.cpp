#include "Kyoto/Materials/FeatureBinding.hpp"

namespace NMaterialFeatures {

int CFeatureGlobalSystemValues::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  return IsAvailable(available, 1) ? 1 : SelectNone(available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureGlobalSystemValues) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      binder.Binder().FlushGlobalConstantBuffer(NGraphics::kGCB_SystemValues);
      return true;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureGlobalSystemValues >;

} // namespace NMaterialFeatures

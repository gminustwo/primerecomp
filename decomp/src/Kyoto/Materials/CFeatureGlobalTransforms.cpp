#include "Kyoto/Materials/FeatureBinding.hpp"

namespace NMaterialFeatures {

int CFeatureGlobalTransforms::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  return IsAvailable(available, 1) ? 1 : SelectNone(available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureGlobalTransforms) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      binder.Binder().FlushGlobalConstantBuffer(NGraphics::kGCB_Transforms);
      return true;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureGlobalTransforms >;

} // namespace NMaterialFeatures

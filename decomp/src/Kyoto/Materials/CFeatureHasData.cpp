#include "Kyoto/Materials/FeatureBinding.hpp"

namespace NMaterialFeatures {

int CFeatureHasData::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  return SelectYesIf(HasData(material, dataIds[0]), available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureHasData) {
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureHasData >;

} // namespace NMaterialFeatures

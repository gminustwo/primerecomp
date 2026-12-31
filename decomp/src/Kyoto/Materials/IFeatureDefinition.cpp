#include "Kyoto/Materials/IFeatureDefinition.hpp"

namespace NMaterialUtil {

const IFeatureDefinition::TNames& IFeatureDefinition::GetDataIdNames() const {
  static const TNames sNone;
  return sNone;
}

const IFeatureDefinition::TNames& IFeatureDefinition::GetSemanticIdNames() const {
  static const TNames sNone;
  return sNone;
}

const IFeatureDefinition::TNames& IFeatureDefinition::GetBindingFlagNames() const {
  static const TNames sNone;
  return sNone;
}

} // namespace NMaterialUtil

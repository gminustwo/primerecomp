#include "Kyoto/Materials/CBakedLightingAtlasMaterialLookupData.hpp"

// The four numbers are looked at as a color and the other way round, as in the game.
CBakedLightingAtlasMaterialLookupData::CBakedLightingAtlasMaterialLookupData(
    EMaterialDataId id, const NBakedLighting::SAtlasLookup& lookup)
: CMaterialColorData(id, reinterpret_cast< const CColor4f& >(lookup)) {}

CBakedLightingAtlasMaterialLookupData::~CBakedLightingAtlasMaterialLookupData() {}

void CBakedLightingAtlasMaterialLookupData::SetLookup(const NBakedLighting::SAtlasLookup& lookup) {
  Color() = reinterpret_cast< const CColor4f& >(lookup);
}

const NBakedLighting::SAtlasLookup& CBakedLightingAtlasMaterialLookupData::GetLookup() const {
  return reinterpret_cast< const NBakedLighting::SAtlasLookup& >(GetColor());
}

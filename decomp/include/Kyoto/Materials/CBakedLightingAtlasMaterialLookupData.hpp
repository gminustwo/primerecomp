#pragma once

#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Materials/CMaterialColorData.hpp"

// A model's part of the texture with a room's baked light, kept as a color.
class CBakedLightingAtlasMaterialLookupData : public CMaterialColorData {
public:
  CBakedLightingAtlasMaterialLookupData(EMaterialDataId id, const NBakedLighting::SAtlasLookup& lookup);
  ~CBakedLightingAtlasMaterialLookupData() override;

  void SetLookup(const NBakedLighting::SAtlasLookup& lookup);
  const NBakedLighting::SAtlasLookup& GetLookup() const;
};
CHECK_SIZEOF(CBakedLightingAtlasMaterialLookupData, 0x20);

#pragma once

#include "Kyoto/Materials/CMaterialData.hpp"
#include "types.h"

class CMaterialTextureTokenData;

// Takes the texture from another material's data, which can be changed.
class CMaterialTextureTokenPtrData : public CMaterialTextureData {
public:
  CMaterialTextureTokenPtrData(EMaterialDataId id, const CMaterialTextureTokenData* data);
  ~CMaterialTextureTokenPtrData() override;
  bool IsReady() const override;
  const CGraphicsTextureToken* GetTexture() const override;
  const CGraphicsTextureSampler* GetTextureSampler() const override;
  uint GetTexCoordIndex() const override;

  void SetTextureData(const CMaterialTextureTokenData* data);

private:
  const CMaterialTextureTokenData* mData;
};
CHECK_SIZEOF(CMaterialTextureTokenPtrData, 0x18);

#include "Kyoto/Materials/CMaterialTextureTokenPtrData.hpp"

#include "Kyoto/Materials/CMaterialTextureTokenData.hpp"

CMaterialTextureTokenPtrData::CMaterialTextureTokenPtrData(EMaterialDataId id, const CMaterialTextureTokenData* data)
: CMaterialTextureData(id), mData(data) {}

CMaterialTextureTokenPtrData::~CMaterialTextureTokenPtrData() {}

const CGraphicsTextureToken* CMaterialTextureTokenPtrData::GetTexture() const {
  return mData != nullptr ? mData->GetTexture() : nullptr;
}

const CGraphicsTextureSampler* CMaterialTextureTokenPtrData::GetTextureSampler() const {
  return mData != nullptr ? mData->GetTextureSampler() : nullptr;
}

void CMaterialTextureTokenPtrData::SetTextureData(const CMaterialTextureTokenData* data) { mData = data; }

bool CMaterialTextureTokenPtrData::IsReady() const { return mData != nullptr && mData->IsReady(); }

uint CMaterialTextureTokenPtrData::GetTexCoordIndex() const { return 0; }

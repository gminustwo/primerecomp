#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Materials/CMaterialTextureRawData.hpp"
#include "Kyoto/Materials/CMaterialTextureTokenData.hpp"

rstl::rc_ptr< CGraphicsTextureSampler >
CMaterialTextureTokenDataStorage::BuildMergedSampler(const STextureUsageInfo& usage,
                                                     const CGraphicsTextureToken& texture) {
  SBuildTextureSamplerParams params =
      SBuildTextureSamplerParams::Simple(usage.mFilter, usage.mWrapU, usage.mWrapV, usage.mWrapW,
                                         SBuildTextureSamplerParams::skDefaultBorder);
  params.mAnisotropy = usage.mAnisotropy;
  params.mBorder = usage.mBorder;
  return CGraphicsServerDevice::BuildTextureSamplerOverride(params, texture);
}

CMaterialTextureTokenDataStorage::CMaterialTextureTokenDataStorage(
    const TCachedToken< CGraphicsTextureToken >& texture, const STextureUsageInfo& usage)
: mReady(false), mTexture(texture), mUsage(usage) {
  mTexture.Lock();
}
CMaterialTextureTokenDataStorage::~CMaterialTextureTokenDataStorage() {}

const CGraphicsTextureToken* CMaterialTextureTokenDataStorage::GetTexture() const {
  return IsReady() ? mTexture.GetLast() : nullptr;
}

bool CMaterialTextureTokenDataStorage::IsReady() const {
  if (!mReady && mTexture.IsAvailable()) {
    mSampler = BuildMergedSampler(mUsage, *mTexture.GetCached());
    mReady = true;
  }
  return mReady;
}

const CGraphicsTextureSampler* CMaterialTextureTokenDataStorage::GetTextureSampler() const {
  if (!IsReady()) {
    return nullptr;
  }
  if (mSampler.get() != nullptr) {
    return mSampler.get();
  }
  const CGraphicsTextureToken* texture = GetTexture();
  return texture != nullptr ? texture->GetDefaultSampler().get() : nullptr;
}

CMaterialTextureTokenData::CMaterialTextureTokenData(
    EMaterialDataId id, const TCachedToken< CGraphicsTextureToken >& texture,
    const STextureUsageInfo& usage)
: CMaterialTextureData(id), mStorage(texture, usage) {}
CMaterialTextureTokenData::~CMaterialTextureTokenData() {}
const CGraphicsTextureToken* CMaterialTextureTokenData::GetTexture() const {
  return mStorage.GetTexture();
}
const CGraphicsTextureSampler* CMaterialTextureTokenData::GetTextureSampler() const {
  return mStorage.GetTextureSampler();
}
uint CMaterialTextureTokenData::GetTexCoordIndex() const { return mStorage.GetTexCoordIndex(); }
bool CMaterialTextureTokenData::IsReady() const { return mStorage.IsReady(); }

CMaterialTextureRawData::CMaterialTextureRawData(
    EMaterialDataId id, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture)
: CMaterialTextureData(id), mTexture(texture), mTexCoordIndex(0) {
  if (mTexture.get() != nullptr) {
    mSampler = mTexture->GetDefaultSampler();
  }
}
CMaterialTextureRawData::CMaterialTextureRawData(
    EMaterialDataId id, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
    const STextureUsageInfo& usage)
: CMaterialTextureData(id), mTexture(texture), mTexCoordIndex(usage.mTexCoordIndex) {
  if (mTexture.get() != nullptr) {
    mSampler = CMaterialTextureTokenDataStorage::BuildMergedSampler(usage, *mTexture.get());
  }
}
CMaterialTextureRawData::CMaterialTextureRawData(
    EMaterialDataId id, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
    const rstl::rc_ptr< CGraphicsTextureSampler >& sampler, uint texCoordIndex)
: CMaterialTextureData(id), mTexture(texture), mSampler(sampler), mTexCoordIndex(texCoordIndex) {}
CMaterialTextureRawData::CMaterialTextureRawData(CMaterialTextureRawData&& other) = default;
CMaterialTextureRawData::CMaterialTextureRawData(const CMaterialTextureRawData& other) = default;
CMaterialTextureRawData&
CMaterialTextureRawData::operator=(CMaterialTextureRawData&& other) = default;
CMaterialTextureRawData::~CMaterialTextureRawData() {}

void CMaterialTextureRawData::SetTexture(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  mTexture = texture;
}
void CMaterialTextureRawData::SetTextureSampler(
    const rstl::rc_ptr< CGraphicsTextureSampler >& sampler) {
  mSampler = sampler;
}
const CGraphicsTextureToken* CMaterialTextureRawData::GetTexture() const { return mTexture.get(); }
const CGraphicsTextureSampler* CMaterialTextureRawData::GetTextureSampler() const {
  return mSampler.get();
}
uint CMaterialTextureRawData::GetTexCoordIndex() const { return mTexCoordIndex; }

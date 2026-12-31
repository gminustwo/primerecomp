#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"
#include "rstl/rc_ptr.hpp"

// A texture that may still be loading. Its sampler is made when it is there.
class CMaterialTextureTokenDataStorage {
public:
  CMaterialTextureTokenDataStorage(const TCachedToken< CGraphicsTextureToken >& texture,
                                   const STextureUsageInfo& usage = STextureUsageInfo());
  ~CMaterialTextureTokenDataStorage();

  bool IsReady() const;
  const CGraphicsTextureToken* GetTexture() const;
  const CGraphicsTextureSampler* GetTextureSampler() const;
  inline uint GetTexCoordIndex() const { return mUsage.mTexCoordIndex; }

  static rstl::rc_ptr< CGraphicsTextureSampler >
  BuildMergedSampler(const STextureUsageInfo& usage, const CGraphicsTextureToken& texture);

private:
  mutable bool mReady;
  mutable TCachedToken< CGraphicsTextureToken > mTexture;
  mutable rstl::rc_ptr< CGraphicsTextureSampler > mSampler;
  STextureUsageInfo mUsage;
};
CHECK_SIZEOF(CMaterialTextureTokenDataStorage, 0x50);

class CMaterialTextureTokenData : public CMaterialTextureData {
public:
  CMaterialTextureTokenData(EMaterialDataId id,
                            const TCachedToken< CGraphicsTextureToken >& texture,
                            const STextureUsageInfo& usage = STextureUsageInfo());
  ~CMaterialTextureTokenData() override;
  bool IsReady() const override;
  const CGraphicsTextureToken* GetTexture() const override;
  const CGraphicsTextureSampler* GetTextureSampler() const override;
  uint GetTexCoordIndex() const override;

private:
  CMaterialTextureTokenDataStorage mStorage;
};
CHECK_SIZEOF(CMaterialTextureTokenData, 0x60);

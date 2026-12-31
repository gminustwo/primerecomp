#pragma once

#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"

struct STextureUsageInfo;

// A texture someone already has.
class CMaterialTextureRawData final : public CMaterialTextureData {
public:
  CMaterialTextureRawData(EMaterialDataId id,
                          const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);
  CMaterialTextureRawData(EMaterialDataId id, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                          const STextureUsageInfo& usage);
  CMaterialTextureRawData(EMaterialDataId id, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                          const rstl::rc_ptr< CGraphicsTextureSampler >& sampler,
                          uint texCoordIndex);
  CMaterialTextureRawData(CMaterialTextureRawData&& other);
  CMaterialTextureRawData(const CMaterialTextureRawData& other);
  ~CMaterialTextureRawData() override;
  bool IsReady() const override { return true; }
  const CGraphicsTextureToken* GetTexture() const override;
  const CGraphicsTextureSampler* GetTextureSampler() const override;
  uint GetTexCoordIndex() const override;

  CMaterialTextureRawData& operator=(CMaterialTextureRawData&& other);

  void SetTexture(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);
  void SetTextureSampler(const rstl::rc_ptr< CGraphicsTextureSampler >& sampler);

private:
  rstl::ncrc_ptr< CGraphicsTextureToken > mTexture;
  rstl::rc_ptr< CGraphicsTextureSampler > mSampler;
  uint mTexCoordIndex;
};
CHECK_SIZEOF(CMaterialTextureRawData, 0x38);

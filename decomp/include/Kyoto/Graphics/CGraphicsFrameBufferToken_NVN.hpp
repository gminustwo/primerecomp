#pragma once

#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken_NVN.hpp"
#include "nvn/nvn.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CGraphicsDevice_NVN;

class CGraphicsFrameBufferToken_NVN final : public CGraphicsFrameBufferToken {
public:
  CGraphicsFrameBufferToken_NVN();
  ~CGraphicsFrameBufferToken_NVN() override;
  bool CanDepthBeUsedAsTextureWhileBoundAsTarget() const override;
  bool ReplaceAttachments(rstl::memory_array< const rstl::ncrc_ptr< CGraphicsTextureToken > > colors,
                          const rstl::ncrc_ptr< CGraphicsTextureToken >& depth) override;
  uint GetColorAttachmentCount() const override;
  rstl::ncrc_ptr< CGraphicsTextureToken > GetColorAttachment(uchar index) const override;
  rstl::ncrc_ptr< CGraphicsTextureToken > GetDepthAttachment() const override;

  void Destroy();
  bool BuildFromParams(CGraphicsDevice_NVN& device, const SBuildFrameBufferParams& params);
  void ReplaceColorAttachment(const rstl::ncrc_ptr< CGraphicsTextureToken_NVN >& texture,
                              uint index);
  bool ResizeWithExistingAllocations(CGraphicsDevice_NVN& device, uint width, uint height);

  // What NVN takes: arrays of pointers.
  inline int GetColorCount() const { return mColorTextures.size(); }
  inline const NVNtexture* const* GetColorTextures() const { return mColorTextures.data(); }
  inline const NVNtextureView* const* GetColorViews() const { return mColorViews.data(); }
  inline const NVNtexture* GetDepthTexture() const { return mDepthTexture; }
  inline const NVNtextureView* GetDepthView() const { return mDepthView; }
  inline const rstl::reserved_vector< rstl::ncrc_ptr< CGraphicsTextureToken_NVN >, 8 >&
  GetColorTokens() const {
    return mColors;
  }

private:
  // The texture itself, or a view of it when not all of it is drawn to.
  rstl::ncrc_ptr< CGraphicsTextureToken_NVN >
  BuildViewForAttachment(CGraphicsDevice_NVN& device,
                         const SRenderTargetBuildParams& target) const;
  void UpdateMetadataFromAttachments();
  inline void AddColor(const rstl::ncrc_ptr< CGraphicsTextureToken_NVN >& texture) {
    mColors.push_back(texture);
    mColorTextures.push_back(texture->TextureNVN());
    mColorViews.push_back(&texture->TextureViewNVN());
  }
  inline void SetDepth(const rstl::ncrc_ptr< CGraphicsTextureToken_NVN >& texture) {
    mDepth = texture;
    mDepthTexture = texture->TextureNVN();
    mDepthView = &texture->TextureViewNVN();
  }

  rstl::reserved_vector< rstl::ncrc_ptr< CGraphicsTextureToken_NVN >, 8 > mColors;
  rstl::reserved_vector< const NVNtexture*, 8 > mColorTextures;
  rstl::reserved_vector< const NVNtextureView*, 8 > mColorViews;
  rstl::optional_object< rstl::ncrc_ptr< CGraphicsTextureToken_NVN > > mDepth;
  const NVNtexture* mDepthTexture;
  const NVNtextureView* mDepthView;
};
CHECK_SIZEOF(CGraphicsFrameBufferToken_NVN, 0x160);

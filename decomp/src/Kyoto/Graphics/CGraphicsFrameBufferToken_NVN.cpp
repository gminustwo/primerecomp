#include "Kyoto/Graphics/CGraphicsFrameBufferToken_NVN.hpp"

typedef rstl::ncrc_ptr< CGraphicsTextureToken_NVN > TTexture;

// Every texture token there is on this console is of our class.
static inline TTexture to_nvn(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  return TTexture(texture, static_cast< CGraphicsTextureToken_NVN* >(texture.get()));
}

CGraphicsFrameBufferToken_NVN::CGraphicsFrameBufferToken_NVN()
: mDepthTexture(nullptr), mDepthView(nullptr) {}

CGraphicsFrameBufferToken_NVN::~CGraphicsFrameBufferToken_NVN() { Destroy(); }

void CGraphicsFrameBufferToken_NVN::Destroy() {
  mColors.clear();
  mColorTextures.clear();
  mColorViews.clear();
  mDepth.clear();
  mDepthTexture = nullptr;
  mDepthView = nullptr;
  SetBaseData(kMS_1, CAABox2i(0, 0, 0, 0));
}

bool CGraphicsFrameBufferToken_NVN::BuildFromParams(CGraphicsDevice_NVN& device,
                                                    const SBuildFrameBufferParams& params) {
  Destroy();
  if (params.mTargets.size() == 0) {
    return true;
  }
  for (const SRenderTargetBuildParams& target : params.mTargets) {
    const TTexture texture = BuildViewForAttachment(device, target);
    switch (target.mAttachment) {
    case kTA_Color:
      AddColor(texture);
      break;
    case kTA_Depth:
      SetDepth(texture);
      break;
    default:
      break;
    }
  }
  UpdateMetadataFromAttachments();
  return true;
}

TTexture CGraphicsFrameBufferToken_NVN::BuildViewForAttachment(
    CGraphicsDevice_NVN& device, const SRenderTargetBuildParams& target) const {
  TTexture texture = to_nvn(target.mTexture);
  if (!texture) {
    return texture;
  }
  if (target.mMipLevel == 0 && target.mFirstLayer == 0 &&
      texture->GetMipLevelRange().mCount == 1 &&
      texture->GetDepthRange().mCount == target.mLayerCount) {
    return texture;
  }
  texture = texture->BuildTextureView(
      device, target.mTexture->GetType(),
      STextureViewDepthRange(target.mFirstLayer, target.mLayerCount),
      STextureViewMipLevelRange(target.mMipLevel, 1));
  return texture;
}

void CGraphicsFrameBufferToken_NVN::UpdateMetadataFromAttachments() {
  EMultiSample multiSample = kMS_1;
  int width = 0;
  int height = 0;
  if (mColors.begin() != mColors.end()) {
    const CGraphicsTextureToken& texture = *mColors.back();
    multiSample = texture.GetMultiSample();
    width = texture.GetWidth();
    height = texture.GetHeight();
  }
  if (mDepth.valid()) {
    const CGraphicsTextureToken& texture = **mDepth;
    multiSample = texture.GetMultiSample();
    width = texture.GetWidth();
    height = texture.GetHeight();
  }
  SetBaseData(multiSample, CAABox2i(0, 0, width, height));
}

void CGraphicsFrameBufferToken_NVN::ReplaceColorAttachment(const TTexture& texture, uint index) {
  if (index < uint(mColors.size())) {
    mColors[index] = texture;
    mColorTextures[index] = texture->TextureNVN();
    mColorViews[index] = &texture->TextureViewNVN();
  }
}

bool CGraphicsFrameBufferToken_NVN::ResizeWithExistingAllocations(CGraphicsDevice_NVN& device,
                                                                  uint width, uint height) {
  for (const TTexture& texture : mColors) {
    if (!texture->ResizeWithExistingAllocation(device, width, height)) {
      return false;
    }
  }
  if (mDepth.valid() && !(*mDepth)->ResizeWithExistingAllocation(device, width, height)) {
    return false;
  }
  UpdateMetadataFromAttachments();
  return true;
}

bool CGraphicsFrameBufferToken_NVN::CanDepthBeUsedAsTextureWhileBoundAsTarget() const {
  return true;
}

bool CGraphicsFrameBufferToken_NVN::ReplaceAttachments(
    rstl::memory_array< const rstl::ncrc_ptr< CGraphicsTextureToken > > colors,
    const rstl::ncrc_ptr< CGraphicsTextureToken >& depth) {
  if (!ValidateAttachments(colors, depth)) {
    return false;
  }
  Destroy();
  for (const rstl::ncrc_ptr< CGraphicsTextureToken >& color : colors) {
    const TTexture texture = to_nvn(color);
    if (texture->TextureNVN() == nullptr) {
      return false;
    }
    AddColor(texture);
  }
  if (depth) {
    const TTexture texture = to_nvn(depth);
    if (texture->TextureNVN() == nullptr) {
      return false;
    }
    SetDepth(texture);
  }
  UpdateMetadataFromAttachments();
  return true;
}

rstl::ncrc_ptr< CGraphicsTextureToken >
CGraphicsFrameBufferToken_NVN::GetColorAttachment(uchar index) const {
  if (int(index) < mColors.size()) {
    return mColors[index];
  }
  return rstl::ncrc_ptr< CGraphicsTextureToken >();
}

rstl::ncrc_ptr< CGraphicsTextureToken > CGraphicsFrameBufferToken_NVN::GetDepthAttachment() const {
  if (mDepth.valid()) {
    return *mDepth;
  }
  return rstl::ncrc_ptr< CGraphicsTextureToken >();
}

uint CGraphicsFrameBufferToken_NVN::GetColorAttachmentCount() const { return mColors.size(); }

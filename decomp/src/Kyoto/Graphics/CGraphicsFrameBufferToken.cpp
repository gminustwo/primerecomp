#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Graphics/NTextureSelection.hpp"

typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;

static inline ETextureAttachment attachment_for(const TTexture& texture) {
  return NTextureFormat::is_depth_format(texture->GetFormat()) ? kTA_Depth : kTA_Color;
}

SRenderTargetBuildParams SRenderTargetBuildParams::BuildTextureTarget(ETextureAttachment attachment,
                                                                      const TTexture& texture) {
  return SRenderTargetBuildParams(attachment, texture, 0, 0, 1);
}

SRenderTargetBuildParams SRenderTargetBuildParams::BuildTextureTarget(ETextureAttachment attachment,
                                                                      const TTexture& texture,
                                                                      uint firstLayer,
                                                                      uint layerCount) {
  return SRenderTargetBuildParams(attachment, texture, 0, firstLayer, layerCount);
}

SRenderTargetBuildParams SRenderTargetBuildParams::BuildTextureTarget(ETextureAttachment attachment,
                                                                      const TTexture& texture,
                                                                      uchar mipLevel,
                                                                      uint firstLayer,
                                                                      uint layerCount) {
  return SRenderTargetBuildParams(attachment, texture, mipLevel, firstLayer, layerCount);
}

SRenderTargetBuildParams::SRenderTargetBuildParams(ETextureAttachment attachment,
                                                   const TTexture& texture, uchar mipLevel,
                                                   uint firstLayer, uint layerCount)
: mAttachment(attachment)
, mTexture(texture)
, mMipLevel(mipLevel)
, mFirstLayer(firstLayer)
, mLayerCount(layerCount) {}

SBuildFrameBufferParams::SBuildFrameBufferParams(ulong)
: mColorCount(0), mDepthCount(0), x8_(0) {}

SBuildFrameBufferParams SBuildFrameBufferParams::Empty() { return SBuildFrameBufferParams(0); }

SBuildFrameBufferParams SBuildFrameBufferParams::FromRenderTargets(
    std::initializer_list< SRenderTargetBuildParams > targets) {
  SBuildFrameBufferParams params(targets.size());
  params.AttachRenderTargets(targets);
  return params;
}

void SBuildFrameBufferParams::AttachRenderTargets(
    std::initializer_list< SRenderTargetBuildParams > targets) {
  for (const SRenderTargetBuildParams& target : targets) {
    AttachTexture(target);
  }
}

SBuildFrameBufferParams
SBuildFrameBufferParams::FromTextures(std::initializer_list< TTexture > textures) {
  SBuildFrameBufferParams params(textures.size());
  params.AttachTextures(textures);
  return params;
}

void SBuildFrameBufferParams::AttachTextures(std::initializer_list< TTexture > textures) {
  for (const TTexture& texture : textures) {
    AttachTexture(SRenderTargetBuildParams(attachment_for(texture), texture, 0, 0, 1));
  }
}

SBuildFrameBufferParams SBuildFrameBufferParams::MultiFromCubeTexture(const TTexture& texture) {
  SBuildFrameBufferParams params(6);
  params.AttachMultiFromCubeTexture(texture);
  return params;
}

void SBuildFrameBufferParams::AttachMultiFromCubeTexture(const TTexture& texture) {
  for (int i = 0; i < 6; ++i) {
    const uint layer = NTextureSelection::get_cube_face_index(ETextureSelection(i));
    AttachTexture(SRenderTargetBuildParams(attachment_for(texture), texture, 0, layer, 1));
  }
}

SBuildFrameBufferParams SBuildFrameBufferParams::MultiFromArrayTexture(const TTexture& texture,
                                                                       uint firstLayer,
                                                                       uint count) {
  SBuildFrameBufferParams params(count);
  params.AttachMultiFromArrayTexture(texture, firstLayer, count);
  return params;
}

void SBuildFrameBufferParams::AttachMultiFromArrayTexture(const TTexture& texture, uint firstLayer,
                                                          uint count) {
  for (uint i = 0; i < count; ++i) {
    AttachTexture(SRenderTargetBuildParams(attachment_for(texture), texture, 0, firstLayer + i, 1));
  }
}

void SBuildFrameBufferParams::AttachTexture(const SRenderTargetBuildParams& target) {
  mTargets.push_back(target);
  IncrementAttachment(target.mAttachment);
}

void SBuildFrameBufferParams::IncrementAttachment(ETextureAttachment attachment) {
  switch (attachment) {
  case kTA_Color:
    ++mColorCount;
    break;
  case kTA_Depth:
    ++mDepthCount;
    break;
  case kTA_2:
    ++x8_;
    break;
  }
}

CGraphicsFrameBufferToken::CGraphicsFrameBufferToken()
: mMultiSample(EMultiSample(0)), mViewport(0, 0, 0, 0), mIsVrsBuffer(false) {}

CGraphicsFrameBufferToken::~CGraphicsFrameBufferToken() {}

void CGraphicsFrameBufferToken::ClearAttachments() {
  ReplaceAttachments(rstl::memory_array< const TTexture >(), TTexture());
}

CVector2i CGraphicsFrameBufferToken::GetViewportDimensions() const {
  const int width = mViewport.GetWidth();
  return CVector2i(width, mViewport.GetHeight());
}

int CGraphicsFrameBufferToken::GetWidth() const { return mViewport.GetWidth(); }

int CGraphicsFrameBufferToken::GetHeight() const { return mViewport.GetHeight(); }

bool CGraphicsFrameBufferToken::HasValidAttachments() const {
  return GetColorAttachmentCount() != 0 || GetDepthAttachment();
}

void CGraphicsFrameBufferToken::ReplaceAttachments(const TTexture& color, const TTexture& depth) {
  if (color) {
    ReplaceAttachments(rstl::memory_array< const TTexture >(&color, 1), depth);
  } else {
    ReplaceAttachments(rstl::memory_array< const TTexture >(), depth);
  }
}

void CGraphicsFrameBufferToken::SetBaseData(EMultiSample multiSample, const CAABox2i& viewport) {
  mMultiSample = multiSample;
  mViewport = viewport;
}

bool CGraphicsFrameBufferToken::ValidateAttachments(rstl::memory_array< const TTexture > colors,
                                                    const TTexture& depth) {
  for (const TTexture& color : colors) {
    if (!color || !NTextureFormat::is_color_format(color->GetFormat())) {
      return false;
    }
  }
  return !depth || NTextureFormat::is_depth_format(depth->GetFormat());
}

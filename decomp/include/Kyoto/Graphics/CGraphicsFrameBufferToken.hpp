#pragma once

#include "Kyoto/Graphics/NMultiSample.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "rstl/initializer_list.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CGraphicsTextureToken;

enum ETextureAttachment : int {
  kTA_Color,
  kTA_Depth,
  kTA_2 // nothing in the game's own code makes one
};

// One texture to draw to, or some of its layers.
struct SRenderTargetBuildParams {
  SRenderTargetBuildParams(ETextureAttachment attachment,
                           const rstl::ncrc_ptr< CGraphicsTextureToken >& texture, uchar mipLevel,
                           uint firstLayer, uint layerCount);

  static SRenderTargetBuildParams
  BuildTextureTarget(ETextureAttachment attachment,
                     const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);
  static SRenderTargetBuildParams
  BuildTextureTarget(ETextureAttachment attachment,
                     const rstl::ncrc_ptr< CGraphicsTextureToken >& texture, uint firstLayer,
                     uint layerCount);
  static SRenderTargetBuildParams
  BuildTextureTarget(ETextureAttachment attachment,
                     const rstl::ncrc_ptr< CGraphicsTextureToken >& texture, uchar mipLevel,
                     uint firstLayer, uint layerCount);

  ETextureAttachment mAttachment;
  rstl::ncrc_ptr< CGraphicsTextureToken > mTexture;
  uchar mMipLevel; // the names of these three are guesses
  uint mFirstLayer;
  uint mLayerCount;
};
CHECK_SIZEOF(SRenderTargetBuildParams, 0x28);

struct SBuildFrameBufferParams {
  explicit SBuildFrameBufferParams(ulong); // the number isn't used

  static SBuildFrameBufferParams Empty();
  static SBuildFrameBufferParams
  FromRenderTargets(std::initializer_list< SRenderTargetBuildParams > targets);
  static SBuildFrameBufferParams
  FromTextures(std::initializer_list< rstl::ncrc_ptr< CGraphicsTextureToken > > textures);
  static SBuildFrameBufferParams
  MultiFromCubeTexture(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);
  static SBuildFrameBufferParams
  MultiFromArrayTexture(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture, uint firstLayer,
                        uint count);

  void AttachRenderTargets(std::initializer_list< SRenderTargetBuildParams > targets);
  void AttachTextures(std::initializer_list< rstl::ncrc_ptr< CGraphicsTextureToken > > textures);
  void AttachMultiFromCubeTexture(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);
  void AttachMultiFromArrayTexture(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                   uint firstLayer, uint count);
  void AttachTexture(const SRenderTargetBuildParams& target);
  void IncrementAttachment(ETextureAttachment attachment);

  uint mColorCount;
  uint mDepthCount;
  uint x8_; // counts the third kind of attachment
  rstl::reserved_vector< SRenderTargetBuildParams, 10 > mTargets;
};
CHECK_SIZEOF(SBuildFrameBufferParams, 0x1a8);

// The textures that are drawn to together.
class CGraphicsFrameBufferToken {
public:
  CGraphicsFrameBufferToken();
  virtual ~CGraphicsFrameBufferToken();
  virtual bool CanDepthBeUsedAsTextureWhileBoundAsTarget() const = 0;
  virtual bool
  ReplaceAttachments(rstl::memory_array< const rstl::ncrc_ptr< CGraphicsTextureToken > > colors,
                     const rstl::ncrc_ptr< CGraphicsTextureToken >& depth) = 0;
  virtual uint GetColorAttachmentCount() const = 0;
  virtual rstl::ncrc_ptr< CGraphicsTextureToken > GetColorAttachment(uchar index) const = 0;
  virtual rstl::ncrc_ptr< CGraphicsTextureToken > GetDepthAttachment() const = 0;

  void ClearAttachments();
  CVector2i GetViewportDimensions() const;
  int GetWidth() const;
  int GetHeight() const;
  inline const CAABox2i& GetViewport() const { return mViewport; }
  bool HasValidAttachments() const;
  void ReplaceAttachments(const rstl::ncrc_ptr< CGraphicsTextureToken >& color,
                          const rstl::ncrc_ptr< CGraphicsTextureToken >& depth);
  void SetBaseData(EMultiSample multiSample, const CAABox2i& viewport);
  // Whether each texture has a format that fits.
  static bool
  ValidateAttachments(rstl::memory_array< const rstl::ncrc_ptr< CGraphicsTextureToken > > colors,
                      const rstl::ncrc_ptr< CGraphicsTextureToken >& depth);

  // Whether it is one of NVariableRateShading. The names are guesses.
  inline bool IsVrsBuffer() const { return mIsVrsBuffer; }
  inline void SetIsVrsBuffer(bool is) { mIsVrsBuffer = is; }

protected:
  EMultiSample mMultiSample;
  CAABox2i mViewport;
  bool mIsVrsBuffer;
};
CHECK_SIZEOF(CGraphicsFrameBufferToken, 0x20);

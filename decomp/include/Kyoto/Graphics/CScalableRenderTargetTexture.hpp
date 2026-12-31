#pragma once

#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "rstl/array.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// The names of the fields and values are guesses.
enum EScalableTextureUsage : int { kSTU_RenderTarget, kSTU_Compute };

struct SScalableTextureDesc {
  static SScalableTextureDesc RenderTarget();

  ETextureType mType;
  EScalableTextureUsage mUsage;
  ETextureFilter mFilter;
};
CHECK_SIZEOF(SScalableTextureDesc, 0xc);

struct SScalableTextureDim {
  inline SScalableTextureDim(uint width, uint height, uint depth, uint mipCount)
  : mWidth(width), mHeight(height), mDepth(depth), mMipCount(mipCount) {}

  uint mWidth;
  uint mHeight;
  uint mDepth;
  uint mMipCount;
};
CHECK_SIZEOF(SScalableTextureDim, 0x10);

// Memory for the largest size a texture may have, and views of the last two sizes in it.
class CScalableRenderTargetTexture {
public:
  typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;

  CScalableRenderTargetTexture(const SScalableTextureDesc& desc);
  CScalableRenderTargetTexture(const TTexture& texture, const SScalableTextureDesc& desc);

  bool IsInitialized() const;
  void InitializeMaximumTexture(const SScalableTextureDim& dim, ETextureFormat format);
  // Which of the two it is, or -1, and whether it is new.
  rstl::pair< int, bool > InitializeScaledTexture(const SScalableTextureDim& dim, TTexture* texture);
  void InitializeScaledTextureWithMipChain(const SScalableTextureDim& dim, TTexture* texture,
                                           rstl::memory_array< TTexture > mips);
  bool GetScaledTextureMatches(const SScalableTextureDim& dim) const;
  ETextureFormat GetFormat() const;
  bool IsExternallyReferenced() const;
  inline const TTexture& GetLastTexture() const { return mLast; } // the name is a guess

private:
  struct SScaledTextureEntry {
    inline SScaledTextureEntry() : mLastUse(0) {}

    TTexture mTexture;
    rstl::reserved_vector< TTexture, 16 > mMips;
    int mLastUse;
  };
  CHECK_SIZEOF(SScaledTextureEntry, 0x120);

  rstl::pair< int, bool > InitializeScaledTextureInternal(const SScalableTextureDim& dim, TTexture* texture);
  bool GetMaximumTextureContains(const SScalableTextureDim& dim) const;
  int GetScaledTextureMatchesIndex(const SScalableTextureDim& dim) const;
  int GetOldestScaledTextureIndex() const;
  inline SBuildTextureParams BuildParams(const SScalableTextureDim& dim, ETextureFormat format) const;

  SScalableTextureDesc mDesc;
  TTexture mMaximum;
  rstl::array< SScaledTextureEntry, 2 > mScaled;
  TTexture mLast;
  int mUseCount;
};
CHECK_SIZEOF(CScalableRenderTargetTexture, 0x278);

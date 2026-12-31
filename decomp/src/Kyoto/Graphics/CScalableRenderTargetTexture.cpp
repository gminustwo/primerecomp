#include "Kyoto/Graphics/CScalableRenderTargetTexture.hpp"

#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsTokenFactory.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/TextureUtil.hpp"
#include "rstl/algorithm.hpp"

SScalableTextureDesc SScalableTextureDesc::RenderTarget() {
  return SScalableTextureDesc{kTT_2D, kSTU_RenderTarget, ETextureFilter(1)};
}

CScalableRenderTargetTexture::CScalableRenderTargetTexture(const SScalableTextureDesc& desc)
: mDesc(desc), mUseCount(0) {}

CScalableRenderTargetTexture::CScalableRenderTargetTexture(const TTexture& texture, const SScalableTextureDesc& desc)
: mDesc(desc), mMaximum(texture), mScaled(), mUseCount(0) {}

bool CScalableRenderTargetTexture::IsInitialized() const { return mMaximum.get() != nullptr; }

SBuildTextureParams CScalableRenderTargetTexture::BuildParams(const SScalableTextureDim& dim,
                                                              ETextureFormat format) const {
  uint usage = 3;
  if (mDesc.mUsage != kSTU_RenderTarget) {
    usage = mDesc.mUsage == kSTU_Compute ? 0x11 : 0;
  }
  return SBuildTextureParams(mDesc.mType, format, EMultiSample(0), dim.mWidth, dim.mHeight, dim.mDepth,
                             uchar(dim.mMipCount), usage, 0,
                             SBuildTextureSamplerParams::Simple(mDesc.mFilter, kTW_Wrap, kTB_None));
}

void CScalableRenderTargetTexture::InitializeMaximumTexture(const SScalableTextureDim& dim, ETextureFormat format) {
  mMaximum = TTexture();
  mScaled.assign(SScaledTextureEntry());
  mLast = TTexture();
  mMaximum = CGraphicsUtil::BuildTexture(BuildParams(dim, format));
}

rstl::pair< int, bool >
CScalableRenderTargetTexture::InitializeScaledTextureInternal(const SScalableTextureDim& dim, TTexture* texture) {
  if (!GetMaximumTextureContains(dim)) {
    const SScalableTextureDim maximum(rstl::max_val(dim.mWidth, mMaximum->GetWidth()),
                                      rstl::max_val(dim.mHeight, mMaximum->GetHeight()),
                                      rstl::max_val(dim.mDepth, mMaximum->GetDepthRange().mCount),
                                      rstl::max_val(dim.mMipCount, uint(mMaximum->GetMipLevelRange().mCount)));
    InitializeMaximumTexture(maximum, mMaximum->GetFormat());
  }
  bool created = false;
  int index = GetScaledTextureMatchesIndex(dim);
  if (index == -1) {
    index = GetOldestScaledTextureIndex();
    SScaledTextureEntry& entry = mScaled[index];
    if (entry.mTexture.get() == nullptr) {
      entry.mTexture = CGraphicsTokenFactory::BuildTextureResourceToken();
    }
    entry.mMips.clear();
    if (texture != nullptr) {
      *texture = TTexture();
    }
    if (!entry.mTexture->RebuildFromExistingAllocation(CGraphicsServerDevice::DefaultDevice(),
                                                       CGraphicsServerDevice::DefaultContext(), *mMaximum,
                                                       BuildParams(dim, mMaximum->GetFormat()))) {
      return rstl::pair< int, bool >(-1, false);
    }
    created = true;
  }
  SScaledTextureEntry& entry = mScaled[index];
  if (texture != nullptr) {
    *texture = entry.mTexture;
  }
  entry.mLastUse = ++mUseCount;
  mLast = entry.mTexture;
  return rstl::pair< int, bool >(index, created);
}

bool CScalableRenderTargetTexture::GetMaximumTextureContains(const SScalableTextureDim& dim) const {
  return mMaximum.get() != nullptr && dim.mWidth <= mMaximum->GetWidth() && dim.mHeight <= mMaximum->GetHeight() &&
         dim.mDepth <= mMaximum->GetDepthRange().mCount && dim.mMipCount <= mMaximum->GetMipLevelRange().mCount;
}

int CScalableRenderTargetTexture::GetScaledTextureMatchesIndex(const SScalableTextureDim& dim) const {
  for (int i = 0; i < 2; ++i) {
    const TTexture& texture = mScaled[i].mTexture;
    if (texture.get() != nullptr &&
        NTextureUtil::size_match_3D(*texture, dim.mWidth, dim.mHeight, dim.mDepth) &&
        texture->GetMipLevelRange().mCount == dim.mMipCount) {
      return i;
    }
  }
  return -1;
}

int CScalableRenderTargetTexture::GetOldestScaledTextureIndex() const {
  return uint(mScaled[1].mLastUse) < uint(mScaled[0].mLastUse) ? 1 : 0;
}

rstl::pair< int, bool > CScalableRenderTargetTexture::InitializeScaledTexture(const SScalableTextureDim& dim,
                                                                              TTexture* texture) {
  return InitializeScaledTextureInternal(dim, texture);
}

void CScalableRenderTargetTexture::InitializeScaledTextureWithMipChain(const SScalableTextureDim& dim,
                                                                       TTexture* texture,
                                                                       rstl::memory_array< TTexture > mips) {
  const rstl::pair< int, bool > found = InitializeScaledTextureInternal(dim, texture);
  if (found.first == -1) {
    return;
  }
  SScaledTextureEntry& entry = mScaled[found.first];
  if (found.second || int(dim.mMipCount) != entry.mMips.size()) {
    const uint count = entry.mTexture->GetMipLevelRange().mCount;
    entry.mMips.clear();
    entry.mMips.resize(count, TTexture());
    if (count == 1) {
      entry.mMips[0] = entry.mTexture;
    } else {
      for (uint i = 0; i < count; ++i) {
        entry.mMips[i] = CGraphicsServerDevice::BuildTextureView(*entry.mTexture, entry.mTexture->GetType(),
                                                                 STextureViewDepthRange(0, 1),
                                                                 STextureViewMipLevelRange(uchar(i), 1));
      }
    }
  }
  TTexture* out = mips.begin();
  for (const TTexture& mip : entry.mMips) {
    *out++ = mip;
  }
}

bool CScalableRenderTargetTexture::GetScaledTextureMatches(const SScalableTextureDim& dim) const {
  return GetScaledTextureMatchesIndex(dim) != -1;
}

ETextureFormat CScalableRenderTargetTexture::GetFormat() const { return mMaximum->GetFormat(); }

bool CScalableRenderTargetTexture::IsExternallyReferenced() const {
  return mLast.get() != nullptr && mLast.GetRefCount() > 2;
}

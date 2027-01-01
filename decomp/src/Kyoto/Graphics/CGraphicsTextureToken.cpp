#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"

#include "Kyoto/Graphics/CGraphicsTextureBufferToken.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Math/CVector3i.hpp"
#include "rstl/memory_array.hpp"

SCopyOffset::SCopyOffset() : mX(0), mY(0), mZ(0) {}

SCopyOffset::SCopyOffset(uint x, uint y, uint z) : mX(x), mY(y), mZ(z) {}

SCopyRegion::SCopyRegion() : mOffset(), mWidth(0), mHeight(0), mDepth(0) {}

SCopyRegion::SCopyRegion(const SCopyOffset& offset, uint width, uint height, uint depth)
: mOffset(offset), mWidth(width), mHeight(height), mDepth(depth) {}

STextureMip::STextureMip() : mSize(0) {}

STextureMip::STextureMip(const rstl::auto_ptr< uchar >& data, ulong size)
: mData(data), mSize(size) {}

SSparseTextureTileLayout::SSparseTextureTileLayout() : mWidth(0), mHeight(0), mDepth(0) {}

SSparseTextureTileLayout::SSparseTextureTileLayout(int width, int height, int depth)
: mWidth(width), mHeight(height), mDepth(depth) {}

SSparseTextureTileLayout::SSparseTextureTileLayout(const CVector3i& size)
: mWidth(size.GetX()), mHeight(size.GetY()), mDepth(size.GetZ()) {}

bool operator==(const SSparseTextureTileLayout& a, const SSparseTextureTileLayout& b) {
  return a.mWidth == b.mWidth && a.mHeight == b.mHeight && a.mDepth == b.mDepth;
}

bool operator!=(const SSparseTextureTileLayout& a, const SSparseTextureTileLayout& b) {
  return a.mWidth != b.mWidth || a.mHeight != b.mHeight || a.mDepth != b.mDepth;
}

SVirtualTextureMappingRequest::SVirtualTextureMappingRequest()
: mTexture(nullptr), x8_(0), x10_(0), x14_(0), x18_(0), x20_(0) {}

SVirtualTextureMappingRequest::SVirtualTextureMappingRequest(const CGraphicsTextureToken* texture,
                                                             ulong x8, uint x10, uint x14, uint x18,
                                                             ulong x20)
: mTexture(texture), x8_(x8), x10_(x10), x14_(x14), x18_(x18), x20_(x20) {}

SBuildTextureParams::SBuildTextureParams(ETextureType type, ETextureFormat format,
                                         EMultiSample multiSample, uint width, uint height,
                                         uint depth, uchar mipCount, uint x30, uint x34,
                                         const SBuildTextureSamplerParams& sampler)
: mType(type)
, mFormat(format)
, mMultiSample(multiSample)
, mWidth(width)
, mHeight(height)
, mDepth(depth)
, mMipCount(mipCount)
, x30_(x30)
, x34_(x34)
, mSampler(sampler) {}

SBuildTextureParams SBuildTextureParams::BuildForRenderTarget(ETextureType type,
                                                              ETextureFormat format,
                                                              ETextureFilter filter,
                                                              ETextureWrap wrap, uint width,
                                                              uint height, uint depth) {
  return SBuildTextureParams(type, format, kMS_1, width, height, depth, 0, 3, 0,
                             SBuildTextureSamplerParams::Simple(
                                 filter, wrap, SBuildTextureSamplerParams::skDefaultBorder));
}

uint SBuildTextureParams::CalculateMipCount(const SBuildTextureParams& params) {
  if (params.mMipCount == 0xff) {
    return 1;
  }
  if (params.mMipCount != 0) {
    return params.mMipCount;
  }
  const uint count = uint(params.mMips.size());
  if (count == 0) {
    return 1;
  }
  return params.mType == kTT_3D ? count : count / params.mDepth;
}

STextureMapping::STextureMapping() : mData(nullptr), mRowPitch(0), mSlicePitch(0) {}

STextureMapping::STextureMapping(void* data, uint rowPitch, uint slicePitch)
: mData(data), mRowPitch(rowPitch), mSlicePitch(slicePitch) {}

STextureViewDepthRange::STextureViewDepthRange() : mFirst(0), mCount(0) {}

STextureViewDepthRange::STextureViewDepthRange(uint first, uint count)
: mFirst(first), mCount(count) {}

STextureViewMipLevelRange::STextureViewMipLevelRange() : mFirst(0), mCount(0) {}

STextureViewMipLevelRange::STextureViewMipLevelRange(uchar first, uchar count)
: mFirst(first), mCount(count) {}

CGraphicsTextureToken::CGraphicsTextureToken()
: mType(ETextureType(-1))
, mFormat(ETextureFormat(-1))
, mMultiSample(EMultiSample(-1))
, mWidth(0)
, mHeight(0)
, x34_(0) {}

CGraphicsTextureToken::~CGraphicsTextureToken() {}

void CGraphicsTextureToken::SetData(ETextureType type, ETextureFormat format,
                                    EMultiSample multiSample, uint width, uint height,
                                    const STextureViewDepthRange& depth,
                                    const STextureViewMipLevelRange& mipLevels,
                                    const STextureViewDepthRange& fullDepth,
                                    const STextureViewMipLevelRange& fullMipLevels, uint x34) {
  mType = type;
  mFormat = format;
  mMultiSample = multiSample;
  mWidth = width;
  mHeight = height;
  mDepth = depth;
  mMipLevels = mipLevels;
  mFullDepth = fullDepth;
  mFullMipLevels = fullMipLevels;
  x34_ = x34;
}

uint CGraphicsTextureToken::GetFullTextureWidth() const { return mWidth << mMipLevels.mFirst; }

uint CGraphicsTextureToken::GetFullTextureHeight() const { return mHeight << mMipLevels.mFirst; }

CVector2i CGraphicsTextureToken::GetDimensions2D() const {
  return CVector2i(int(mWidth), int(mHeight));
}

CVector3i CGraphicsTextureToken::GetDimensions3D() const {
  return CVector3i::FromXYZ(int(mWidth), int(mHeight), int(mDepth.mCount));
}

bool CGraphicsTextureToken::SaveZCullInformation(CGraphicsDeviceContext& context) { return true; }

bool CGraphicsTextureToken::RestoreZCullInformation(CGraphicsDeviceContext& context) {
  return true;
}

CScopedGraphicsTextureMapper::CScopedGraphicsTextureMapper(CGraphicsDeviceContext& context,
                                                           CGraphicsTextureToken& texture,
                                                           CGraphicsTextureToken::EMapType type)
: mContext(context), mTexture(texture) {
  mTexture.Map(mContext, type, mMapping);
}

CScopedGraphicsTextureMapper::~CScopedGraphicsTextureMapper() {
  if (mMapping.mData != nullptr) {
    mTexture.Unmap(mContext);
  }
}

STextureBufferMapping::STextureBufferMapping()
: mWidth(0)
, mHeight(0)
, mFormat(ETextureFormat(-1))
, mType(ETextureType(-1))
, mData(nullptr)
, mRowPitch(0) {}

SBuildTextureBufferParams::SBuildTextureBufferParams() : x0_(0) {}

CGraphicsTextureBufferToken::CGraphicsTextureBufferToken() {}

CGraphicsTextureBufferToken::~CGraphicsTextureBufferToken() {}

CScopedGraphicsTextureBufferMapper::CScopedGraphicsTextureBufferMapper(
    CGraphicsDeviceContext& context, CGraphicsTextureBufferToken& buffer,
    CGraphicsTextureBufferToken::EMapType type)
: mContext(context), mBuffer(buffer) {
  mBuffer.Map(mContext, type, mMapping);
}

CScopedGraphicsTextureBufferMapper::~CScopedGraphicsTextureBufferMapper() {
  if (mMapping.mData != nullptr) {
    mBuffer.Unmap(mContext);
  }
}

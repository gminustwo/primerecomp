#include "Kyoto/Graphics/NTextureFormat.hpp"

#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Math/CVector3i.hpp"
#include "Kyoto/NAssetTypesList.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

bool NTextureFormat::is_color_format(ETextureFormat format) {
  return !is_depth_format(format) && !is_stencil_format(format);
}

bool NTextureFormat::is_depth_format(ETextureFormat format) {
  switch (format) {
  case kTFmt_Depth16:
  case kTFmt_Depth17:
  case kTFmt_Depth24Stencil8:
  case kTFmt_Depth32:
    return true;
  default:
    return false;
  }
}

bool NTextureFormat::is_stencil_format(ETextureFormat format) {
  return format == kTFmt_Depth24Stencil8;
}

bool NTextureFormat::is_compressed_format(ETextureFormat format) {
  const CVector2i block = get_block_pixel_dimensions(format);
  return block.GetX() > 1 || block.GetY() > 1;
}

CVector2i NTextureFormat::get_block_pixel_dimensions(ETextureFormat format) {
  switch (format) {
  case kTFmt_Bc1Unorm:
  case kTFmt_Bc1Srgb:
  case kTFmt_Bc2Unorm:
  case kTFmt_Bc2Srgb:
  case kTFmt_Bc3Unorm:
  case kTFmt_Bc3Srgb:
  case kTFmt_Bc4Unorm:
  case kTFmt_Bc4Snorm:
  case kTFmt_Bc5Unorm:
  case kTFmt_Bc5Snorm:
  case kTFmt_Bc6hUfloat:
  case kTFmt_Bc6hFloat:
  case kTFmt_Bc7Unorm:
  case kTFmt_Bc7Srgb:
  case kTFmt_Astc4x4Unorm:
  case kTFmt_Astc4x4Srgb:
    return CVector2i(4, 4);
  case kTFmt_Astc5x4Unorm:
  case kTFmt_Astc5x4Srgb:
    return CVector2i(5, 4);
  case kTFmt_Astc5x5Unorm:
  case kTFmt_Astc5x5Srgb:
    return CVector2i(5, 5);
  case kTFmt_Astc6x5Unorm:
  case kTFmt_Astc6x5Srgb:
    return CVector2i(6, 5);
  case kTFmt_Astc6x6Unorm:
  case kTFmt_Astc6x6Srgb:
    return CVector2i(6, 6);
  case kTFmt_Astc8x5Unorm:
  case kTFmt_Astc8x5Srgb:
    return CVector2i(8, 5);
  case kTFmt_Astc8x6Unorm:
  case kTFmt_Astc8x6Srgb:
    return CVector2i(8, 6);
  case kTFmt_Astc8x8Unorm:
  case kTFmt_Astc8x8Srgb:
    return CVector2i(8, 8);
  case kTFmt_Astc10x5Unorm:
  case kTFmt_Astc10x5Srgb:
    return CVector2i(10, 5);
  case kTFmt_Astc10x6Unorm:
  case kTFmt_Astc10x6Srgb:
    return CVector2i(10, 6);
  case kTFmt_Astc10x8Unorm:
  case kTFmt_Astc10x8Srgb:
    return CVector2i(10, 8);
  case kTFmt_Astc10x10Unorm:
  case kTFmt_Astc10x10Srgb:
    return CVector2i(10, 10);
  case kTFmt_Astc12x10Unorm:
  case kTFmt_Astc12x10Srgb:
    return CVector2i(12, 10);
  case kTFmt_Astc12x12Unorm:
  case kTFmt_Astc12x12Srgb:
    return CVector2i(12, 12);
  default:
    return CVector2i(1, 1);
  }
}

ETextureFormat NTextureFormat::get_uncompressed_format(ETextureFormat format) {
  if (!is_compressed_format(format)) {
    return format;
  }
  switch (format) {
  case kTFmt_Bc4Unorm:
    return kTFmt_R8Unorm;
  case kTFmt_Bc4Snorm:
    return kTFmt_R8Snorm;
  case kTFmt_Bc5Unorm:
    return kTFmt_Rg8Unorm;
  case kTFmt_Bc5Snorm:
    return kTFmt_Rg8Snorm;
  case kTFmt_Bc6hUfloat:
  case kTFmt_Bc6hFloat:
    return kTFmt_R11G11B10Float;
  default:
    return is_srgb_format(format) ? kTFmt_Rgba8Srgb : kTFmt_Rgba8Unorm;
  }
}

bool NTextureFormat::is_srgb_format(ETextureFormat format) {
  switch (format) {
  case kTFmt_Rgba8Srgb:
  case kTFmt_Bc1Srgb:
  case kTFmt_Bc2Srgb:
  case kTFmt_Bc3Srgb:
  case kTFmt_Bc7Srgb:
  case kTFmt_Astc4x4Srgb:
  case kTFmt_Astc5x4Srgb:
  case kTFmt_Astc5x5Srgb:
  case kTFmt_Astc6x5Srgb:
  case kTFmt_Astc6x6Srgb:
  case kTFmt_Astc8x5Srgb:
  case kTFmt_Astc8x6Srgb:
  case kTFmt_Astc8x8Srgb:
  case kTFmt_Astc10x5Srgb:
  case kTFmt_Astc10x6Srgb:
  case kTFmt_Astc10x8Srgb:
  case kTFmt_Astc10x10Srgb:
  case kTFmt_Astc12x10Srgb:
  case kTFmt_Astc12x12Srgb:
    return true;
  default:
    return false;
  }
}

ETextureFormat NTextureFormat::get_equivalent_srgb_format(ETextureFormat format) {
  if (is_srgb_format(format)) {
    return format;
  }
  switch (format) {
  case kTFmt_Rgba8Unorm:
    return kTFmt_Rgba8Srgb;
  case kTFmt_Bc1Unorm:
    return kTFmt_Bc1Srgb;
  case kTFmt_Bc2Unorm:
    return kTFmt_Bc2Srgb;
  case kTFmt_Bc3Unorm:
    return kTFmt_Bc3Srgb;
  case kTFmt_Bc7Unorm:
    return kTFmt_Bc7Srgb;
  case kTFmt_Astc4x4Unorm:
    return kTFmt_Astc4x4Srgb;
  case kTFmt_Astc5x4Unorm:
    return kTFmt_Astc5x4Srgb;
  case kTFmt_Astc5x5Unorm:
    return kTFmt_Astc5x5Srgb;
  case kTFmt_Astc6x5Unorm:
    return kTFmt_Astc6x5Srgb;
  case kTFmt_Astc6x6Unorm:
    return kTFmt_Astc6x6Srgb;
  case kTFmt_Astc8x5Unorm:
    return kTFmt_Astc8x5Srgb;
  case kTFmt_Astc8x6Unorm:
    return kTFmt_Astc8x6Srgb;
  case kTFmt_Astc8x8Unorm:
    return kTFmt_Astc8x8Srgb;
  case kTFmt_Astc10x5Unorm:
    return kTFmt_Astc10x5Srgb;
  case kTFmt_Astc10x6Unorm:
    return kTFmt_Astc10x6Srgb;
  case kTFmt_Astc10x8Unorm:
    return kTFmt_Astc10x8Srgb;
  case kTFmt_Astc10x10Unorm:
    return kTFmt_Astc10x10Srgb;
  case kTFmt_Astc12x10Unorm:
    return kTFmt_Astc12x10Srgb;
  case kTFmt_Astc12x12Unorm:
    return kTFmt_Astc12x12Srgb;
  default:
    return kTFmt_Invalid;
  }
}

uint NTextureFormat::get_bytes_per_block(ETextureFormat format) {
  switch (format) {
  case kTFmt_R8Unorm:
  case kTFmt_R8Snorm:
  case kTFmt_R8Uint:
  case kTFmt_R8Sint:
  case kTFmt_Depth16:
    return 1;
  case kTFmt_R16Unorm:
  case kTFmt_R16Snorm:
  case kTFmt_R16Uint:
  case kTFmt_R16Sint:
  case kTFmt_R16Float:
  case kTFmt_Depth17:
  case kTFmt_Rg8Unorm:
  case kTFmt_Rg8Snorm:
  case kTFmt_34:
  case kTFmt_35:
    return 2;
  case kTFmt_Rgb8Unorm:
    return 3;
  case kTFmt_R32Uint:
  case kTFmt_R32Sint:
  case kTFmt_Rgba8Unorm:
  case kTFmt_Rgba8Srgb:
  case kTFmt_Depth24Stencil8:
  case kTFmt_Depth32:
  case kTFmt_R11G11B10Float:
  case kTFmt_R32Float:
  case kTFmt_36:
  case kTFmt_37:
  case kTFmt_38:
  case kTFmt_39:
  case kTFmt_40:
  case kTFmt_41:
  case kTFmt_42:
  case kTFmt_52:
    return 4;
  case kTFmt_Rgba16Float:
  case kTFmt_Bc1Unorm:
  case kTFmt_Bc1Srgb:
  case kTFmt_43:
  case kTFmt_44:
  case kTFmt_45:
  case kTFmt_46:
  case kTFmt_47:
  case kTFmt_48:
  case kTFmt_49:
    return 8;
  case kTFmt_Rgba32Float:
  case kTFmt_Bc2Unorm:
  case kTFmt_Bc2Srgb:
  case kTFmt_Bc3Unorm:
  case kTFmt_Bc3Srgb:
  case kTFmt_Bc4Unorm:
  case kTFmt_Bc4Snorm:
  case kTFmt_Bc5Unorm:
  case kTFmt_Bc5Snorm:
  case kTFmt_50:
  case kTFmt_51:
  case kTFmt_Astc4x4Unorm:
  case kTFmt_Astc5x4Unorm:
  case kTFmt_Astc5x5Unorm:
  case kTFmt_Astc6x5Unorm:
  case kTFmt_Astc6x6Unorm:
  case kTFmt_Astc8x5Unorm:
  case kTFmt_Astc8x6Unorm:
  case kTFmt_Astc8x8Unorm:
  case kTFmt_Astc10x5Unorm:
  case kTFmt_Astc10x6Unorm:
  case kTFmt_Astc10x8Unorm:
  case kTFmt_Astc10x10Unorm:
  case kTFmt_Astc12x10Unorm:
  case kTFmt_Astc12x12Unorm:
  case kTFmt_Astc4x4Srgb:
  case kTFmt_Astc5x4Srgb:
  case kTFmt_Astc5x5Srgb:
  case kTFmt_Astc6x5Srgb:
  case kTFmt_Astc6x6Srgb:
  case kTFmt_Astc8x5Srgb:
  case kTFmt_Astc8x6Srgb:
  case kTFmt_Astc8x8Srgb:
  case kTFmt_Astc10x5Srgb:
  case kTFmt_Astc10x6Srgb:
  case kTFmt_Astc10x8Srgb:
  case kTFmt_Astc10x10Srgb:
  case kTFmt_Astc12x10Srgb:
  case kTFmt_Astc12x12Srgb:
  case kTFmt_Bc6hUfloat:
  case kTFmt_Bc6hFloat:
  case kTFmt_Bc7Unorm:
  case kTFmt_Bc7Srgb:
    return 16;
  default:
    return 0;
  }
}

static inline uint blocks_for(uint pixels, uint blockSize) {
  const uint blocks = (pixels + blockSize - 1) / blockSize;
  return blocks == 0 ? 1 : blocks;
}

uint NTextureFormat::get_bytes_per_row(ETextureFormat format, uint width) {
  const CVector2i block = get_block_pixel_dimensions(format);
  const uint bytes = get_bytes_per_block(format);
  return blocks_for(width, block.GetX()) * bytes;
}

uint NTextureFormat::get_bytes_per_image(ETextureFormat format, uint width, uint height) {
  const CVector2i block = get_block_pixel_dimensions(format);
  const uint bytes = get_bytes_per_block(format);
  return blocks_for(width, block.GetX()) * bytes * blocks_for(height, block.GetY());
}

namespace NTextureFormat {

const uint skMetaDataVersion = 5;
const CFourCC k4CC_TextureAsset('T', 'X', 'T', 'R');
const CFourCC k4CC_TextureHeader('H', 'E', 'A', 'D');
const CFourCC k4CC_GPUData('G', 'P', 'U', ' ');

uint QueryTextureReaderVersion() { return NAssetTypesList::query_asset_type_info_by_type('TXTR')->mVersion; }

uint QueryTextureWriterVersion() { return NAssetTypesList::query_asset_type_info_by_type('TXTR')->mWriterVersion; }

CObjectTag build_texture_tag(const CObjectId& id, const CObjectId& owner) {
  return CObjectTag('TXTR', id, owner, nullptr);
}

STextureSamplerData::STextureSamplerData()
: mFlags(0)
, mFilter(ETextureFilter(1))
, mMipFilter(ETextureMipFilter(1))
, mWrapU(ETextureWrap(1))
, mWrapV(ETextureWrap(1))
, mWrapW(ETextureWrap(1))
, mAnisotropy(ETextureAnisotropicRatio(0)) {}

STextureSamplerData::STextureSamplerData(CInputStream& in)
: mFlags(in.ReadUint32())
, mFilter(ETextureFilter(in.ReadUint8()))
, mMipFilter(ETextureMipFilter(in.ReadUint8()))
, mWrapU(ETextureWrap(in.ReadUint8()))
, mWrapV(ETextureWrap(in.ReadUint8()))
, mWrapW(ETextureWrap(in.ReadUint8()))
, mAnisotropy(ETextureAnisotropicRatio(in.ReadUint8())) {}

void STextureSamplerData::PutTo(COutputStream& out) const {
  out.WriteUint32(mFlags);
  out.WriteUint8(uchar(mFilter));
  out.WriteUint8(uchar(mMipFilter));
  out.WriteUint8(uchar(mWrapU));
  out.WriteUint8(uchar(mWrapV));
  out.WriteUint8(uchar(mWrapW));
  out.WriteUint8(uchar(mAnisotropy));
}

SBuildTextureSamplerParams BuildSamplerParams(const STextureSamplerData& data) {
  SBuildTextureSamplerParams params = SBuildTextureSamplerParams::Simple(
      data.mFilter, data.mWrapU, data.mWrapV, data.mWrapW, SBuildTextureSamplerParams::skDefaultBorder);
  params.mMipFilter = data.mMipFilter;
  params.mAnisotropy = data.mAnisotropy;
  params.x2c_ = (data.mFlags & 2) != 0;
  return params;
}

STextureHeader::STextureHeader()
: mType(ETextureType(-1))
, mFormat(kTFmt_Invalid)
, mWidth(0)
, mHeight(0)
, mDepth(0)
, mTileMode(0)
, mSwizzle(0) {}

STextureHeader::STextureHeader(CInputStream& in)
: mType(ETextureType(in.ReadInt32()))
, mFormat(ETextureFormat(in.ReadInt32()))
, mWidth(in.ReadUint32())
, mHeight(in.ReadUint32())
, mDepth(in.ReadUint32())
, mTileMode(in.ReadUint32())
, mSwizzle(in.ReadUint32())
, mMipSizes(in)
, mSampler(in) {}

void STextureHeader::PutTo(COutputStream& out) const {
  out.WriteInt32(mType);
  out.WriteInt32(mFormat);
  out.WriteUint32(mWidth);
  out.WriteUint32(mHeight);
  out.WriteUint32(mDepth);
  out.WriteUint32(mTileMode);
  out.WriteUint32(mSwizzle);
  mMipSizes.PutTo(out);
  mSampler.PutTo(out);
}

SReadInfo::SReadInfo() : mType(kRT_Invalid), mOffset(0), mSize(0) {}

SReadInfo::SReadInfo(EReadType type, uint offset, uint size) : mType(type), mOffset(offset), mSize(size) {}

SReadInfo::SReadInfo(CInputStream& in)
: mType(EReadType(in.ReadUint8())), mOffset(in.ReadUint32()), mSize(in.ReadUint32()) {}

void SReadInfo::PutTo(COutputStream& out) const {
  out.WriteUint8(uchar(mType));
  out.WriteUint32(mOffset);
  out.WriteUint32(mSize);
}

SCompressedBufferInfo::SCompressedBufferInfo() : mIndex(0), mOffset(0), mSize(0), mDestOffset(0), mDestSize(0) {}

SCompressedBufferInfo::SCompressedBufferInfo(uint index, uint offset, uint size, uint destOffset, uint destSize)
: mIndex(index), mOffset(offset), mSize(size), mDestOffset(destOffset), mDestSize(destSize) {}

SCompressedBufferInfo::SCompressedBufferInfo(CInputStream& in)
: mIndex(in.ReadUint32())
, mOffset(in.ReadUint32())
, mSize(in.ReadUint32())
, mDestOffset(in.ReadUint32())
, mDestSize(in.ReadUint32()) {}

void SCompressedBufferInfo::PutTo(COutputStream& out) const {
  out.WriteUint32(mIndex);
  out.WriteUint32(mOffset);
  out.WriteUint32(mSize);
  out.WriteUint32(mDestOffset);
  out.WriteUint32(mDestSize);
}

SMetaData::SMetaData()
: mVersion(skMetaDataVersion), x4_(0), x8_(0), mHeadSize(0), mAlignment(1), mGpuSize(0) {}

SMetaData::SMetaData(CInputStream& in)
: mVersion(in.ReadUint32())
, x4_(in.ReadUint32())
, x8_(in.ReadUint32())
, mHeadSize(in.ReadUint32())
, mAlignment(in.ReadUint32())
, mGpuSize(in.ReadUint32())
, mReads(in)
, mBuffers(in) {}

uint SMetaData::PeekVersion(CInputStream& in) { return in.ReadUint32(CInputStream::kRA_Peek); }

void SMetaData::PutTo(COutputStream& out) const {
  out.WriteUint32(mVersion);
  out.WriteUint32(x4_);
  out.WriteUint32(x8_);
  out.WriteUint32(mHeadSize);
  out.WriteUint32(mAlignment);
  out.WriteUint32(mGpuSize);
  mReads.PutTo(out);
  mBuffers.PutTo(out);
}

static CVector3i get_tile_blocks(ETextureType type, int bits) {
  if (type == kTT_2D) {
    switch (bits) {
    case 8:
      return CVector3i::FromXYZ(256, 256, 1);
    case 16:
      return CVector3i::FromXYZ(256, 128, 1);
    case 32:
      return CVector3i::FromXYZ(128, 128, 1);
    case 64:
      return CVector3i::FromXYZ(128, 64, 1);
    case 128:
      return CVector3i::FromXYZ(64, 64, 1);
    }
  } else if (type == kTT_3D) {
    switch (bits) {
    case 8:
      return CVector3i::FromXYZ(64, 32, 32);
    case 16:
      return CVector3i::FromXYZ(32, 32, 32);
    case 32:
      return CVector3i::FromXYZ(32, 32, 16);
    case 64:
      return CVector3i::FromXYZ(32, 16, 16);
    case 128:
      return CVector3i::FromXYZ(16, 16, 16);
    }
  }
  return CVector3i::skZeroVector;
}

CVector3i get_sparse_texture_tile_layout(ETextureType type, ETextureFormat format) {
  const int bytes = get_bytes_per_block(format);
  const CVector2i block = get_block_pixel_dimensions(format);
  const CVector3i tile = get_tile_blocks(type, bytes * 8);
  if (tile.GetX() * tile.GetY() * tile.GetZ() * bytes != 0x10000) {
    return CVector3i::skZeroVector;
  }
  return CVector3i::FromXYZ(tile.GetX() * block.GetX(), tile.GetY() * block.GetY(), tile.GetZ());
}

} // namespace NTextureFormat

#pragma once

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;
class CVector2i;
class CVector3i;
enum ETextureAnisotropicRatio : int;
enum ETextureFilter : int;
enum ETextureMipFilter : int;
enum ETextureType : int;
enum ETextureWrap : int;
struct SBuildTextureSamplerParams;

// The names are guesses from the sizes and from what the functions below say about each.
enum ETextureFormat : int {
  kTFmt_Invalid = -1,
  kTFmt_R8Unorm,
  kTFmt_R8Snorm,
  kTFmt_R8Uint,
  kTFmt_R8Sint,
  kTFmt_R16Unorm,
  kTFmt_R16Snorm,
  kTFmt_R16Uint,
  kTFmt_R16Sint,
  kTFmt_R16Float,
  kTFmt_R32Uint,
  kTFmt_R32Sint,
  kTFmt_Rgb8Unorm,
  kTFmt_Rgba8Unorm,
  kTFmt_Rgba8Srgb,
  kTFmt_Rgba16Float,
  kTFmt_Rgba32Float,
  kTFmt_Depth16, // the first depth format; the four are only told apart by their sizes
  kTFmt_Depth17,
  kTFmt_Depth24Stencil8,
  kTFmt_Depth32,
  kTFmt_Bc1Unorm,
  kTFmt_Bc1Srgb,
  kTFmt_Bc2Unorm,
  kTFmt_Bc2Srgb,
  kTFmt_Bc3Unorm,
  kTFmt_Bc3Srgb,
  kTFmt_Bc4Unorm,
  kTFmt_Bc4Snorm,
  kTFmt_Bc5Unorm,
  kTFmt_Bc5Snorm,
  kTFmt_R11G11B10Float,
  kTFmt_R32Float,
  kTFmt_Rg8Unorm,
  kTFmt_Rg8Snorm,
  kTFmt_34,
  kTFmt_35,
  kTFmt_36,
  kTFmt_37,
  kTFmt_38,
  kTFmt_39,
  kTFmt_40,
  kTFmt_41,
  kTFmt_42,
  kTFmt_43,
  kTFmt_44,
  kTFmt_45,
  kTFmt_46,
  kTFmt_47,
  kTFmt_48,
  kTFmt_49,
  kTFmt_50,
  kTFmt_51,
  kTFmt_52,
  kTFmt_Astc4x4Unorm,
  kTFmt_Astc5x4Unorm,
  kTFmt_Astc5x5Unorm,
  kTFmt_Astc6x5Unorm,
  kTFmt_Astc6x6Unorm,
  kTFmt_Astc8x5Unorm,
  kTFmt_Astc8x6Unorm,
  kTFmt_Astc8x8Unorm,
  kTFmt_Astc10x5Unorm,
  kTFmt_Astc10x6Unorm,
  kTFmt_Astc10x8Unorm,
  kTFmt_Astc10x10Unorm,
  kTFmt_Astc12x10Unorm,
  kTFmt_Astc12x12Unorm,
  kTFmt_Astc4x4Srgb,
  kTFmt_Astc5x4Srgb,
  kTFmt_Astc5x5Srgb,
  kTFmt_Astc6x5Srgb,
  kTFmt_Astc6x6Srgb,
  kTFmt_Astc8x5Srgb,
  kTFmt_Astc8x6Srgb,
  kTFmt_Astc8x8Srgb,
  kTFmt_Astc10x5Srgb,
  kTFmt_Astc10x6Srgb,
  kTFmt_Astc10x8Srgb,
  kTFmt_Astc10x10Srgb,
  kTFmt_Astc12x10Srgb,
  kTFmt_Astc12x12Srgb,
  kTFmt_Bc6hUfloat,
  kTFmt_Bc6hFloat,
  kTFmt_Bc7Unorm,
  kTFmt_Bc7Srgb
};

namespace NTextureFormat {
extern const uint skMetaDataVersion;
extern const CFourCC k4CC_TextureAsset;
extern const CFourCC k4CC_TextureHeader;
extern const CFourCC k4CC_GPUData;

// The names of the fields of these structures are guesses.
struct STextureSamplerData {
  STextureSamplerData();
  STextureSamplerData(CInputStream& in);
  void PutTo(COutputStream& out) const;

  uint mFlags; // bit 1 goes to the sampler's x2c_
  ETextureFilter mFilter;
  ETextureMipFilter mMipFilter;
  ETextureWrap mWrapU;
  ETextureWrap mWrapV;
  ETextureWrap mWrapW;
  ETextureAnisotropicRatio mAnisotropy;
};
CHECK_SIZEOF(STextureSamplerData, 0x1c);

struct STextureHeader {
  STextureHeader();
  STextureHeader(CInputStream& in);
  void PutTo(COutputStream& out) const;

  ETextureType mType;
  ETextureFormat mFormat;
  uint mWidth;
  uint mHeight;
  uint mDepth;
  uint mTileMode;
  uint mSwizzle;
  rstl::vector< uint > mMipSizes;
  STextureSamplerData mSampler;
};
CHECK_SIZEOF(STextureHeader, 0x50);

enum EReadType : int { kRT_Invalid = -1 };

// A part of the file to read.
struct SReadInfo {
  SReadInfo();
  SReadInfo(EReadType type, uint offset, uint size);
  SReadInfo(CInputStream& in);
  void PutTo(COutputStream& out) const;

  EReadType mType;
  uint mOffset;
  uint mSize;
};
CHECK_SIZEOF(SReadInfo, 0xc);

struct SCompressedBufferInfo {
  SCompressedBufferInfo();
  SCompressedBufferInfo(uint index, uint offset, uint size, uint destOffset, uint destSize);
  SCompressedBufferInfo(CInputStream& in);
  void PutTo(COutputStream& out) const;

  uint mIndex;
  uint mOffset;
  uint mSize;
  uint mDestOffset;
  uint mDestSize;
};
CHECK_SIZEOF(SCompressedBufferInfo, 0x14);

struct SMetaData {
  SMetaData();
  SMetaData(CInputStream& in);
  void PutTo(COutputStream& out) const;
  static uint PeekVersion(CInputStream& in);

  uint mVersion;
  uint x4_;
  uint x8_;
  uint mHeadSize; // of the part that is read first
  uint mAlignment;
  uint mGpuSize;
  rstl::reserved_vector< SReadInfo, 2 > mReads;
  rstl::reserved_vector< SCompressedBufferInfo, 2 > mBuffers;
};
CHECK_SIZEOF(SMetaData, 0x60);

uint QueryTextureReaderVersion();
uint QueryTextureWriterVersion();

CObjectTag build_texture_tag(const CObjectId& id, const CObjectId& owner);

bool is_color_format(ETextureFormat format);
bool is_depth_format(ETextureFormat format);
bool is_stencil_format(ETextureFormat format);
bool is_compressed_format(ETextureFormat format);
bool is_srgb_format(ETextureFormat format);
// 1 by 1 when the format isn't compressed.
CVector2i get_block_pixel_dimensions(ETextureFormat format);
// The format itself when it isn't compressed.
ETextureFormat get_uncompressed_format(ETextureFormat format);
// Invalid when there is none.
ETextureFormat get_equivalent_srgb_format(ETextureFormat format);
uint get_bytes_per_block(ETextureFormat format);
uint get_bytes_per_row(ETextureFormat format, uint width);
uint get_bytes_per_image(ETextureFormat format, uint width, uint height);
SBuildTextureSamplerParams BuildSamplerParams(const STextureSamplerData& data);
// The pixels in one 64 KB tile; zero when there is none.
CVector3i get_sparse_texture_tile_layout(ETextureType type, ETextureFormat format);
} // namespace NTextureFormat

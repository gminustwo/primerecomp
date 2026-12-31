#include "Kyoto/Graphics/CGraphicsTextureToken_NVN.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/CFrameDelayedKiller_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsDescriptorTable_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsDevice_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsTextureBufferToken_NVN.hpp"
#include "Kyoto/Graphics/NVNUtil.hpp"
#include "Kyoto/Graphics/TextureUtil.hpp"
#include "Kyoto/Math/CAABox3i.hpp"
#include "rstl/construct.hpp"

// Flags of SBuildTextureParams (x30_), as far as they matter here. Names are guesses.
enum EBuildFlags {
  kBF_RenderTarget = 1 << 1,
  kBF_Sparse = 1 << 5,
  kBF_Tiled = 1 << 6, // memory of its own behind the virtual one
  kBF_Virtual = 1 << 7,
  kBF_AdaptiveZCull = 1 << 8 // what NVN does with it isn't known
};

// Flags of NVN's textures.
enum ETextureFlagsNVN {
  kTFN_Compressible = 0x8,
  kTFN_Linear = 0x10,
  kTFN_Sparse = 0x20,
  kTFN_1000 = 0x1000
};

static inline int GetTargetNVN(ETextureType type) {
  static const int skTargets[] = {0, 1, 2, 8, 3, 4, 5, 6, 9};
  return uint(type) < 9 ? skTargets[type] : 1;
}

// NVN's formats of textures, by ETextureFormat.
struct SFormatNVN {
  int mFormat;
  int mFormatNVN;
};
static const SFormatNVN skFormats[] = {
    {0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 6}, {5, 7}, {6, 8}, {7, 9}, {8, 5}, {9, 11}, {10, 12},
    {11, 25}, {12, 37}, {13, 56}, {14, 41}, {15, 46}, {16, 50}, {17, 50}, {18, 53}, {19, 52},
    {20, 66}, {21, 70}, {22, 67}, {23, 71}, {24, 68}, {25, 72}, {26, 73}, {27, 74}, {28, 75},
    {29, 76}, {30, 63}, {31, 10}, {32, 13}, {33, 14}, {34, 15}, {35, 16}, {36, 17}, {37, 18},
    {38, 31}, {39, 20}, {40, 21}, {41, 61}, {42, 62}, {43, 23}, {44, 24}, {45, 22}, {46, 42},
    {47, 43}, {48, 44}, {49, 45}, {50, 47}, {51, 48}, {52, 0}, {53, 121}, {54, 122}, {55, 123},
    {56, 124}, {57, 125}, {58, 126}, {59, 127}, {60, 128}, {61, 129}, {62, 130}, {63, 131},
    {64, 132}, {65, 133}, {66, 134}, {67, 135}, {68, 136}, {69, 137}, {70, 138}, {71, 139},
    {72, 140}, {73, 141}, {74, 142}, {75, 143}, {76, 144}, {77, 145}, {78, 146}, {79, 147},
    {80, 148}, {81, 80}, {82, 79}, {83, 77}, {84, 78},
};

static rstl::optional_object< uint > GetRowPitch(ETextureFormat format, uint width) {
  switch (format) {
  case kTFmt_R8Unorm:
  case kTFmt_R8Snorm:
  case kTFmt_R8Uint:
  case kTFmt_R8Sint:
    return width;
  case kTFmt_R16Unorm:
  case kTFmt_R16Snorm:
  case kTFmt_R16Uint:
  case kTFmt_R16Sint:
  case kTFmt_R16Float:
  case kTFmt_Rg8Unorm:
  case kTFmt_Rg8Snorm:
  case kTFmt_34:
  case kTFmt_35:
    return width * 2;
  case kTFmt_Rgb8Unorm:
    return width * 3;
  case kTFmt_R32Uint:
  case kTFmt_R32Sint:
  case kTFmt_Rgba8Unorm:
  case kTFmt_Rgba8Srgb:
  case kTFmt_R11G11B10Float:
  case kTFmt_R32Float:
  case kTFmt_36:
  case kTFmt_37:
  case kTFmt_38:
  case kTFmt_39:
  case kTFmt_40:
    return width * 4;
  case kTFmt_Rgba16Float:
  case kTFmt_43:
  case kTFmt_44:
  case kTFmt_45:
  case kTFmt_46:
  case kTFmt_47:
  case kTFmt_48:
  case kTFmt_49:
    return width * 8;
  case kTFmt_Rgba32Float:
  case kTFmt_50:
  case kTFmt_51:
    return width * 16;
  default:
    return rstl::optional_object< uint >();
  }
}

// Takes over whatever is set in the other.
static void CopyTextureView(NVNtextureView& to, const NVNtextureView& from) {
  int a;
  int b;
  int c;
  int d;
  if (pfnc_nvnTextureViewGetLevels(&from, &a, &b) == 1) {
    pfnc_nvnTextureViewSetLevels(&to, a, b);
  }
  if (pfnc_nvnTextureViewGetLayers(&from, &a, &b) == 1) {
    pfnc_nvnTextureViewSetLayers(&to, a, b);
  }
  if (pfnc_nvnTextureViewGetFormat(&from, &a) == 1) {
    pfnc_nvnTextureViewSetFormat(&to, a);
  }
  if (pfnc_nvnTextureViewGetSwizzle(&from, &a, &b, &c, &d) == 1) {
    pfnc_nvnTextureViewSetSwizzle(&to, a, b, c, d);
  }
  if (pfnc_nvnTextureViewGetDepthStencilMode(&from, &a) == 1) {
    pfnc_nvnTextureViewSetDepthStencilMode(&to, a);
  }
  if (pfnc_nvnTextureViewGetTarget(&from, &a) == 1) {
    pfnc_nvnTextureViewSetTarget(&to, a);
  }
}

static bool SetSampler(rstl::rc_ptr< CGraphicsTextureSampler >& sampler,
                       CGraphicsDevice_NVN& device, const SBuildTextureSamplerParams& params) {
  const rstl::rc_ptr< CGraphicsTextureSampler_NVN > cached = device.GetCachedTextureSampler(
      SBuildTextureSamplerParams_NVN(params, TTextureSamplerFlagsNVN()));
  if (cached.get() == nullptr) {
    return false;
  }
  sampler = cached;
  return true;
}

// The data goes there by way of a buffer. With the first bit of access this waits until it is done.
static bool FillNVNTextureFromLinearData(NVNcommandBuffer& commands, CGraphicsDevice_NVN& device,
                                         const NVNtexture& texture, uint access, const uchar* data,
                                         ulong size, const NVNcopyRegion& region) {
  const rstl::ncrc_ptr< IGraphicsPoolAlloc > memory = CGraphicsPoolAllocator::Alloc(
      size, uint(NVNUtil::get_buffer_alignment(NVNUtil::kA_4)),
      SGraphicsAllocCtx(kGMC_3, rstl::string_l("FillNVNTextureFromLinearData")),
      SGraphicsPoolAttrs(kGMT_0, NVNUtil::get_mem_flags_for_sequential_cpu_access(size)));
  if (memory.get() == nullptr) {
    return false;
  }
  memory->CopyFrom(data, size, 0, true);
  NVNbufferBuilder builder;
  pfnc_nvnBufferBuilderSetDefaults(&builder);
  if (access & CGraphicsTextureToken_NVN::kCA_Read) {
    NVNManaged::CBuffer buffer;
    if (!buffer.Init(device, builder, memory, size)) {
      return false;
    }
    pfnc_nvnCommandBufferCopyBufferToTexture(&commands, buffer.GetAddress(), &texture, nullptr,
                                             &region, 0);
    CGraphicsServerDevice::NVN_FlushQueueCommandBufferAndStall();
  } else {
    rstl::single_ptr< NVNManaged::CBuffer > buffer(
        new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6)) NVNManaged::CBuffer());
    if (!buffer->Init(device, builder, memory, size)) {
      return false;
    }
    pfnc_nvnCommandBufferCopyBufferToTexture(&commands, buffer->GetAddress(), &texture, nullptr,
                                             &region, 0);
    CFrameDelayedKiller_NVN::AddBuffer(rstl::move(buffer));
  }
  return true;
}

static inline CGraphicsDeviceContext_NVN& ToNVN(CGraphicsDeviceContext& context) {
  return static_cast< CGraphicsDeviceContext_NVN& >(context);
}

static inline bool RegisterTexture(CGraphicsTextureToken_NVN& texture) {
  CGraphicsDescriptorTable_NVN* const table = CGraphicsServerDevice::NVN_DescriptorTable();
  return table != nullptr && table->RegisterTextures(&texture, 1);
}

SGraphicsTextureLoadContext_NVN::SGraphicsTextureLoadContext_NVN()
: mType(ETextureType(-1))
, mMultiSample(EMultiSample(0))
, mWidth(0)
, mHeight(0)
, mDepth(0)
, mFormat(kTFmt_Invalid)
, mSampler(SBuildTextureSamplerParams::Invalid())
, mFirstLevel(0)
, mLevels(0) {}

SGraphicsTextureSparseTileContext_NVN::SGraphicsTextureSparseTileContext_NVN()
: mType(ETextureType(-1))
, mMultiSample(EMultiSample(0))
, mWidth(0)
, mHeight(0)
, mDepth(0)
, mFormat(kTFmt_Invalid)
, mSampler(SBuildTextureSamplerParams::Invalid())
, mLevels(0) {}

SGraphicsTextureDisplayContext_NVN::SGraphicsTextureDisplayContext_NVN()
: mWidth(0)
, mHeight(0)
, mFormat(kTFmt_Invalid)
, mSampler(SBuildTextureSamplerParams::Invalid()) {}

CGraphicsTextureToken_NVN::CGraphicsTextureToken_NVN()
: mView()
, mTextureHandle(~0ul)
, mImageHandle(~0ul)
, mDescriptorId(-1)
, mStorageSize(0)
, mStorageAlign(0)
, mViewStorageSize(0)
, mViewStorageAlign(0)
, mFlags(0)
, mStorageWidth(0)
, mStorageHeight(0)
, mRowStride(0)
, mMapType(-1)
, mStreamingHandle(NTextureStreaming::kInvalidHandle)
, mBlendLodLevel(0xff) {
  pfnc_nvnTextureViewSetDefaults(&mView);
}

CGraphicsTextureToken_NVN::~CGraphicsTextureToken_NVN() { Destroy(); }

void CGraphicsTextureToken_NVN::Destroy() {
  ShutdownResources_GraphicsThread();
  ShutdownResources_AnyThread();
}

bool CGraphicsTextureToken_NVN::Map(CGraphicsDeviceContext& context,
                                    CGraphicsTextureToken::EMapType type,
                                    STextureMapping& mapping) {
  CGraphicsDeviceContext_NVN& contextNVN = ToNVN(context);
  if (type == EMapType(0)) {
    if (x34_ & kCA_Read) {
      return MapTextureForRead(contextNVN.Device(), contextNVN.Commands(), mapping);
    }
  } else if (type == EMapType(1)) {
    if (x34_ & kCA_Write) {
      return MapTextureForWriteDiscard(contextNVN.Device(), mapping);
    }
  }
  return false;
}

bool CGraphicsTextureToken_NVN::MapTextureForRead(CGraphicsDevice_NVN& device,
                                                  NVNcommandBuffer& commands,
                                                  STextureMapping& mapping) {
  if (mFlags & kTFN_Linear) {
    IGraphicsPoolAlloc* const memory =
        mPhysicalMemory.get() != nullptr ? mPhysicalMemory.get() : mTexture->GetMemory().get();
    mapping = STextureMapping(memory->GetPointer(), mRowStride, mHeight * mRowStride);
  } else {
    const NVNManaged::CTexture* const texture = mTexture.get();
    if (texture == nullptr) {
      return false;
    }
    const rstl::optional_object< uint > pitch = GetRowPitch(mFormat, mWidth);
    if (!pitch.valid()) {
      return false;
    }
    if (!(mMappingBuffer.HasBuffer()
              ? mMappingBuffer.ReplaceBuffer(device, nullptr, uint(mStorageSize))
              : InitMappingBuffer(device))) {
      return false;
    }
    const NVNcopyRegion region =
        NVNUtil::build_copy_region(0, 0, 0, mWidth, mHeight, mDepth.mCount);
    pfnc_nvnCommandBufferCopyTextureToBuffer(&commands, &texture->GetTexture(), &mView, &region,
                                             mMappingBuffer.GetAddress(), 0);
    CGraphicsServerDevice::NVN_FlushQueueCommandBufferAndStall();
    SGraphicsBufferLockRange range;
    range.mOffset = 0;
    range.mSize = uint(mStorageSize);
    void* const pointer = mMappingBuffer.LockBufferForRead(range);
    if (pointer == nullptr) {
      return false;
    }
    mapping = STextureMapping(pointer, *pitch, mHeight * *pitch);
  }
  mMapType = 0;
  return true;
}

bool CGraphicsTextureToken_NVN::MapTextureForWriteDiscard(CGraphicsDevice_NVN& device,
                                                          STextureMapping& mapping) {
  const rstl::optional_object< uint > pitch = GetRowPitch(mFormat, mWidth);
  if (!pitch.valid()) {
    return false;
  }
  if (!mMappingBuffer.HasBuffer() && !InitMappingBuffer(device)) {
    return false;
  }
  SGraphicsBufferLockRange range;
  range.mOffset = 0;
  range.mSize = uint(mStorageSize);
  void* const pointer = mMappingBuffer.LockBufferForWriteDiscard(device, range);
  if (pointer == nullptr) {
    return false;
  }
  mapping = STextureMapping(pointer, *pitch, mHeight * *pitch);
  mMapType = 1;
  return true;
}

void CGraphicsTextureToken_NVN::Unmap(CGraphicsDeviceContext& context) {
  if (mMapType == 1) {
    FinishedWriteDiscardUnmapping(ToNVN(context).Commands());
  } else if (mMapType == 0) {
    FinishReadUnmapping();
  }
  mMapType = -1;
}

bool CGraphicsTextureToken_NVN::FinishReadUnmapping() {
  if (!(mFlags & kTFN_Linear)) {
    SGraphicsBufferLockRange range;
    range.mOffset = 0;
    range.mSize = uint(mStorageSize);
    mMappingBuffer.UnlockBuffer(range);
  }
  return true;
}

bool CGraphicsTextureToken_NVN::FinishedWriteDiscardUnmapping(NVNcommandBuffer& commands) {
  if (!mMappingBuffer.HasBuffer()) {
    return false;
  }
  SGraphicsBufferLockRange range;
  range.mOffset = 0;
  range.mSize = uint(mStorageSize);
  mMappingBuffer.UnlockBuffer(range);
  const NVNManaged::CTexture* const texture = mTexture.get();
  if (texture == nullptr) {
    return false;
  }
  const NVNcopyRegion region = NVNUtil::build_copy_region(0, 0, 0, mWidth, mHeight, mDepth.mCount);
  pfnc_nvnCommandBufferCopyBufferToTexture(&commands, mMappingBuffer.GetAddress(),
                                           &texture->GetTexture(), &mView, &region, 0);
  if (x34_ & kCA_Read) {
    CGraphicsServerDevice::NVN_FlushQueueCommandBufferAndStall();
  }
  return true;
}

void CGraphicsTextureToken_NVN::UpdateFromMemory(CGraphicsDeviceContext& context,
                                                 const uchar* data, uint, uint size, uint,
                                                 uint layer, const CAABox3i& box) {
  CGraphicsDeviceContext_NVN& contextNVN = ToNVN(context);
  const CVector3i& min = box.GetMinPoint();
  const CVector3i& max = box.GetMaxPoint();
  const NVNcopyRegion region = NVNUtil::build_copy_region(
      uint(min.GetX()), uint(min.GetY()), layer, uint(max.GetX() - min.GetX()),
      uint(max.GetY() - min.GetY()), uint(max.GetZ() - min.GetZ()));
  FillNVNTextureFromLinearData(contextNVN.Commands(), contextNVN.Device(), mTexture->GetTexture(),
                               0, data, size, region);
}

NVNtexture* CGraphicsTextureToken_NVN::TextureNVN() {
  return HasTexture() ? &mTexture->Texture() : nullptr;
}

const rstl::rc_ptr< CGraphicsTextureSampler >& CGraphicsTextureToken_NVN::GetDefaultSampler() const {
  return mSampler;
}

const SSparseTextureTileLayout* CGraphicsTextureToken_NVN::GetSparseTileLayout() const {
  return &mTileLayout;
}

bool CGraphicsTextureToken_NVN::MapVirtualTiles(
    CGraphicsDeviceContext&, rstl::memory_array< const SVirtualTextureMappingRequest > tiles) {
  return MapVirtualTiles(tiles);
}

bool CGraphicsTextureToken_NVN::MapVirtualTiles(
    rstl::memory_array< const SVirtualTextureMappingRequest > tiles) {
  if (tiles.size() == 0) {
    return true;
  }
  if (mTexture.get() == nullptr || mTexture->GetMemory().get() == nullptr) {
    return false;
  }
  const rstl::ncrc_ptr< IGraphicsPoolAlloc >& memory = mTexture->GetMemory();
  const ulong count = ulong(tiles.size());
  rstl::single_ptr< uchar > allocated;
  NVNmappingRequest* requests;
  if (count < 16) {
    requests =
        static_cast< NVNmappingRequest* >(__builtin_alloca(count * sizeof(NVNmappingRequest)));
  } else {
    allocated.reset(static_cast< uchar* >(
        CMemory::Alloc(count * sizeof(NVNmappingRequest), IAllocator::EHint(0),
                       IAllocator::EScope(1), 8, "NA", "NVNmappingRequest")));
    requests = reinterpret_cast< NVNmappingRequest* >(allocated.get());
  }
  for (ulong i = 0; i < count; ++i) {
    const SVirtualTextureMappingRequest& tile = tiles[long(i)];
    NVNmappingRequest& request = requests[i];
    if (tile.mTexture == nullptr) {
      request.mPool = nullptr;
      request.mPhysicalOffset = 0;
    } else {
      IGraphicsPoolAlloc* const physical =
          static_cast< const CGraphicsTextureToken_NVN* >(tile.mTexture)->mPhysicalMemory.get();
      if (physical == nullptr) {
        return false;
      }
      request.mPool = &physical->GetMemoryPool();
      request.mPhysicalOffset = physical->GetOffset();
    }
    request.mVirtualOffset = memory->GetOffset() + tile.x8_;
    request.mSize = tile.x20_;
    request.mStorageClass = pfnc_nvnTextureGetStorageClass(&mTexture->GetTexture());
  }
  return pfnc_nvnMemoryPoolMapVirtual(&memory->GetMemoryPool(), int(count), requests) != 0;
}

bool CGraphicsTextureToken_NVN::RebuildFromExistingAllocation(CGraphicsDevice& device,
                                                              CGraphicsDeviceContext& context,
                                                              const CGraphicsTextureToken& other,
                                                              const SBuildTextureParams& params) {
  const CGraphicsTextureToken_NVN& otherNVN =
      static_cast< const CGraphicsTextureToken_NVN& >(other);
  if (otherNVN.mTexture.get() == nullptr || otherNVN.mTexture->GetMemory().get() == nullptr) {
    return false;
  }
  NVNcommandBuffer& commands = ToNVN(context).Commands();
  return BuildFromParams(static_cast< CGraphicsDevice_NVN& >(device), commands, params,
                         otherNVN.mTexture->GetMemory());
}

bool CGraphicsTextureToken_NVN::BuildFromParams(
    CGraphicsDevice_NVN& device, NVNcommandBuffer& commands, const SBuildTextureParams& params,
    const rstl::ncrc_ptr< IGraphicsPoolAlloc >& existing) {
  Destroy();
  if ((params.x30_ & kBF_Tiled) && (params.x30_ & kBF_Virtual)) {
    return false;
  }
  const uchar levels = uchar(SBuildTextureParams::CalculateMipCount(params));
  const bool hasData = params.mMips.size() != 0;
  if (levels > 1 && hasData) {
    return false;
  }
  uint flags = 0;
  if ((params.x34_ & kCA_Read) && uchar(SBuildTextureParams::CalculateMipCount(params)) == 1 &&
      params.mType == kTT_2D && !(params.x30_ & kBF_RenderTarget)) {
    flags |= kTFN_Linear;
  }
  if (NTextureFormat::is_depth_format(params.mFormat) || (params.x30_ & kBF_RenderTarget)) {
    flags |= kTFN_Compressible;
    if ((params.x30_ & kBF_AdaptiveZCull) && NTextureFormat::is_color_format(params.mFormat)) {
      flags |= kTFN_1000;
    }
  }
  flags |= params.x30_ & kBF_Sparse;

  const STextureViewDepthRange depthRange(0, params.mDepth);
  const STextureViewMipLevelRange levelRange(0, levels);
  SetData(params.mType, params.mFormat, params.mMultiSample, params.mWidth, params.mHeight,
          depthRange, levelRange, depthRange, levelRange, params.x34_);

  NVNtextureBuilder builder;
  if (!SetupTextureBuilder(builder, flags, params.mType, params.mFormat, params.mMultiSample,
                           params.mWidth, params.mHeight, params.mDepth, levels)) {
    return false;
  }
  ulong dataSize = 0;
  for (int i = 0; i < params.mMips.size(); ++i) {
    dataSize += params.mMips[i].mSize;
  }
  ulong rowSize = 0;
  ulong rowStride = 0;
  if (flags & kTFN_Linear) {
    ulong size = dataSize;
    if (size == 0) {
      size = NTextureFormat::get_bytes_per_image(params.mFormat, params.mWidth, params.mHeight);
    }
    rowSize = size / (mDepth.mCount * mHeight);
    const ulong align = uint(device.GetInfo(NVNdeviceInfo(0x38)));
    rowStride = (rowSize + align - 1) & -align;
    pfnc_nvnTextureBuilderSetStride(&builder, long(rowStride));
  }
  // The game makes these again and never uses them.
  const STextureViewDepthRange unusedDepth(0, params.mDepth);
  const STextureViewMipLevelRange unusedLevels(0, levels);
  SetNVNData(device, builder, params.mWidth, params.mHeight);

  const uint memoryFlags = (params.x30_ & (kBF_Tiled | kBF_Virtual))
                               ? NVNUtil::get_mem_flags_for_virtual_memory_pool()
                               : NVNUtil::get_mem_flags_for_sequential_cpu_access(mStorageSize);
  rstl::ncrc_ptr< IGraphicsPoolAlloc > memory = existing;
  if (memory.get() != nullptr && memory->GetSize() < mStorageSize) {
    memory = rstl::ncrc_ptr< IGraphicsPoolAlloc >();
  }
  if (memory.get() == nullptr) {
    memory = CGraphicsPoolAllocator::Alloc(
        mStorageSize, mStorageAlign,
        SGraphicsAllocCtx(kGMC_3, rstl::string_l("CGraphicsTextureToken_NVN::BuildFromParams")),
        SGraphicsPoolAttrs(kGMT_1, memoryFlags | (flags & kTFN_Compressible) << 4));
    if (memory.get() == nullptr) {
      return false;
    }
  }
  mTexture.reset(
      new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6)) NVNManaged::CTexture());
  if (!mTexture->Init(device, builder, memory)) {
    return false;
  }
  if (params.x30_ & kBF_Tiled) {
    const uint physicalFlags = NVNUtil::get_mem_flags_for_physical_memory_pool();
    mPhysicalMemory = CGraphicsPoolAllocator::Alloc(
        mStorageSize, mStorageAlign,
        SGraphicsAllocCtx(kGMC_3, rstl::string_l("CGraphicsTextureToken_NVN::BuildFromParams")),
        SGraphicsPoolAttrs(kGMT_1, physicalFlags));
    const SVirtualTextureMappingRequest request(this, 0, 0, 0, 0, mStorageSize);
    if (!MapVirtualTiles(rstl::memory_array< const SVirtualTextureMappingRequest >(&request, 1))) {
      return false;
    }
  }

  if (hasData) {
    rstl::single_ptr< uchar > joined;
    const uchar* data;
    if (params.mMips.size() < 2) {
      data = params.mMips[0].mData.get();
    } else {
      joined.reset(static_cast< uchar* >(
          CMemory::Alloc(dataSize, IAllocator::EHint(0), IAllocator::EScope(1), 8, "NA", "uint8")));
      data = joined.get();
      uint offset = 0;
      for (int i = 0; i < params.mMips.size(); ++i) {
        CBasics::FastMemCopy(joined.get() + offset, params.mMips[i].mData.get(),
                             params.mMips[i].mSize);
        offset += uint(params.mMips[i].mSize);
      }
    }
    if (flags & kTFN_Linear) {
      IGraphicsPoolAlloc& linear = *memory;
      const uint rows = params.mHeight;
      uchar* to = static_cast< uchar* >(linear.GetPointer());
      for (uint i = rows; i != 0; --i) {
        CBasics::FastMemCopy(to, data, rowSize);
        to += rowStride;
        data += rowSize;
      }
      if (linear.GetAttrs().mFlags & SGraphicsPoolAttrs::kF_CpuCached) {
        linear.Flush(0, linear.GetSize());
      }
    } else {
      const NVNcopyRegion region = NVNUtil::build_copy_region(0, 0, 0, params.mWidth,
                                                              params.mHeight, params.mDepth);
      if (!FillNVNTextureFromLinearData(commands, device, mTexture->GetTexture(), x34_, data,
                                        dataSize, region)) {
        return false;
      }
    }
  }

  if (!SetSampler(mSampler, device, params.mSampler)) {
    return false;
  }
  if (!(params.x30_ & kBF_Tiled)) {
    if (!RegisterTexture(*this)) {
      return false;
    }
    CacheBindingHandles(device);
  }
  return true;
}

bool CGraphicsTextureToken_NVN::SetupTextureBuilder(NVNtextureBuilder& builder, uint flags,
                                                    ETextureType type, ETextureFormat format,
                                                    EMultiSample multiSample, uint width,
                                                    uint height, uint depth, uint levels) {
  if (format == kTFmt_52) {
    return false;
  }
  const int formatNVN = skFormats[format].mFormatNVN;
  pfnc_nvnTextureBuilderSetDefaults(&builder);
  pfnc_nvnTextureBuilderSetSize3D(&builder, int(width), int(height), int(depth));
  pfnc_nvnTextureBuilderSetTarget(&builder, GetTargetNVN(type));
  pfnc_nvnTextureBuilderSetFormat(&builder, formatNVN);
  pfnc_nvnTextureBuilderSetLevels(&builder, int(levels));
  pfnc_nvnTextureBuilderSetFlags(&builder, int(flags));
  pfnc_nvnTextureBuilderSetSamples(
      &builder, multiSample == EMultiSample(0)
                    ? 0
                    : int(NMultiSample::multisample_value_to_sample_count(multiSample)));
  return true;
}

void CGraphicsTextureToken_NVN::SetNVNData(CGraphicsDevice_NVN& device, NVNtextureBuilder& builder,
                                           uint width, uint height) {
  device.QueryTextureStatsFromBuilder(builder, mStorageSize, mStorageAlign, mFlags);
  mStorageWidth = width;
  mStorageHeight = height;
  mViewStorageSize = mStorageSize;
  mViewStorageAlign = mStorageAlign;
  if (mFlags & kTFN_Linear) {
    mRowStride = uint(pfnc_nvnTextureBuilderGetStride(&builder));
  }
  if (mFlags & kTFN_Sparse) {
    NVNtextureSparseTileLayout layout;
    device.QuerySparseTileLayoutFromBuilder(builder, layout);
    mTileLayout.mWidth = int(layout.mStorage[1]);
    mTileLayout.mHeight = int(layout.mStorage[2]);
    mTileLayout.mDepth = int(layout.mStorage[3]);
  }
}

void CGraphicsTextureToken_NVN::CacheBindingHandles(const CGraphicsDevice_NVN& device) {
  const int id = mDescriptorId;
  mTextureHandle =
      pfnc_nvnDeviceGetTextureHandle(&device.GetDevice(), id, int(GetSamplerId()));
  mImageHandle = pfnc_nvnDeviceGetImageHandle(&device.GetDevice(), id);
}

bool CGraphicsTextureToken_NVN::BuildFromContext(CGraphicsDevice_NVN& device,
                                                 SGraphicsTextureLoadContext_NVN& context) {
  const STextureViewDepthRange fullDepth(0, context.mDepth);
  const STextureViewMipLevelRange fullLevels(0, uchar(context.mLevels));
  const STextureViewDepthRange depth(0, context.mDepth);
  const uchar first = uchar(context.mFirstLevel);
  const STextureViewMipLevelRange levels(first, uchar(context.mLevels - first));
  uint width = context.mWidth >> context.mFirstLevel;
  uint height = context.mHeight >> context.mFirstLevel;
  width = width > 1 ? width : 1;
  height = height > 1 ? height : 1;
  SetData(context.mType, context.mFormat, context.mMultiSample, width, height, depth, levels,
          fullDepth, fullLevels, 0);

  NVNtextureBuilder builder;
  if (!SetupTextureBuilder(builder, 0, context.mType, context.mFormat, context.mMultiSample,
                           context.mWidth, context.mHeight, context.mDepth, context.mLevels)) {
    return false;
  }
  SetNVNData(device, builder, context.mWidth, context.mHeight);
  IGraphicsPoolAlloc* const memory = context.mMemory.get();
  memory->Flush(0, memory->GetSize());
  mTexture.reset(
      new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6)) NVNManaged::CTexture());
  if (!mTexture->Init(device, builder, context.mMemory)) {
    return false;
  }
  if (levels.mFirst != 0) {
    pfnc_nvnTextureViewSetLevels(&mView, levels.mFirst, levels.mCount);
  }
  if (!SetSampler(mSampler, device, context.mSampler) || !RegisterTexture(*this)) {
    return false;
  }
  CacheBindingHandles(device);
  return true;
}

bool CGraphicsTextureToken_NVN::BuildForSparseTile(
    CGraphicsDevice_NVN& device, const SGraphicsTextureSparseTileContext_NVN& context) {
  Destroy();
  const STextureViewDepthRange depth(0, context.mDepth);
  const STextureViewMipLevelRange levels(0, uchar(context.mLevels));
  SetData(context.mType, context.mFormat, context.mMultiSample, context.mWidth, context.mHeight,
          depth, levels, depth, levels, 0);

  NVNtextureBuilder builder;
  if (!SetupTextureBuilder(builder, 0, context.mType, context.mFormat, context.mMultiSample,
                           context.mWidth, context.mHeight, context.mDepth, context.mLevels)) {
    return false;
  }
  SetNVNData(device, builder, context.mWidth, context.mHeight);
  IGraphicsPoolAlloc* const memory = context.mPhysicalMemory.get();
  memory->Flush(0, memory->GetSize());
  if (context.mVirtualMemory.get() != nullptr) {
    mTexture.reset(new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6))
                       NVNManaged::CTexture());
    if (!mTexture->Init(device, builder, context.mVirtualMemory)) {
      return false;
    }
  }
  mPhysicalMemory = context.mPhysicalMemory;
  if (mTexture.get() != nullptr) {
    const SVirtualTextureMappingRequest request(this, 0, uint(mStorageSize), 0, 0, mStorageSize);
    if (!MapVirtualTiles(rstl::memory_array< const SVirtualTextureMappingRequest >(&request, 1))) {
      return false;
    }
  }
  return SetSampler(mSampler, device, context.mSampler);
}

bool CGraphicsTextureToken_NVN::BuildForDisplay(CGraphicsDevice_NVN& device,
                                                const SGraphicsTextureDisplayContext_NVN& context) {
  const STextureViewDepthRange depth(0, 1);
  const STextureViewMipLevelRange levels(0, 1);
  SetData(kTT_2D, context.mFormat, EMultiSample(0), context.mWidth, context.mHeight, depth, levels,
          depth, levels, 0);

  NVNtextureBuilder builder;
  if (!SetupTextureBuilder(builder, kTFN_Compressible | 1, kTT_2D, context.mFormat,
                           EMultiSample(0), context.mWidth, context.mHeight, 1, 1)) {
    return false;
  }
  SetNVNData(device, builder, context.mWidth, context.mHeight);
  const uint memoryFlags = NVNUtil::get_mem_flags_for_no_cpu_access(mStorageSize);
  const rstl::ncrc_ptr< IGraphicsPoolAlloc > memory = CGraphicsPoolAllocator::Alloc(
      mStorageSize, mStorageAlign,
      SGraphicsAllocCtx(kGMC_3, rstl::string_l("CGraphicsTextureToken_NVN::BuildForDisplay")),
      SGraphicsPoolAttrs(kGMT_1, memoryFlags | kTFN_Compressible << 4));
  if (memory.get() == nullptr) {
    return false;
  }
  mTexture.reset(
      new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6)) NVNManaged::CTexture());
  if (!mTexture->Init(device, builder, memory) ||
      !SetSampler(mSampler, device, context.mSampler) || !RegisterTexture(*this)) {
    return false;
  }
  CacheBindingHandles(device);
  return true;
}

bool CGraphicsTextureToken_NVN::ResizeWithExistingAllocation(CGraphicsDevice_NVN& device,
                                                             uint width, uint height) {
  if (mWidth == width && mHeight == height) {
    return true;
  }
  if (mTexture.get() == nullptr) {
    return false;
  }
  const uint flags = uint(pfnc_nvnTextureGetFlags(&mTexture->GetTexture()));
  rstl::single_ptr< NVNManaged::CTexture > texture(rstl::move(mTexture));
  rstl::rc_ptr< CGraphicsTextureSampler > sampler(rstl::move(mSampler));
  Destroy();
  SetData(mType, mFormat, mMultiSample, width, height, mDepth, mMipLevels, mFullDepth,
          mFullMipLevels, x34_);

  NVNtextureBuilder builder;
  if (!SetupTextureBuilder(builder, flags, mType, mFormat, mMultiSample, width, height,
                           mDepth.mCount, mMipLevels.mCount)) {
    return false;
  }
  SetNVNData(device, builder, width, height);
  mTexture = rstl::move(texture);
  mSampler = rstl::move(sampler);
  if (!RegisterTexture(*this)) {
    return false;
  }
  CacheBindingHandles(device);
  return true;
}

const NVNtexture* CGraphicsTextureToken_NVN::GetTextureNVN() const {
  return HasTexture() ? &mTexture->GetTexture() : nullptr;
}

NVNtextureView& CGraphicsTextureToken_NVN::TextureViewNVN() { return mView; }

const NVNtextureView& CGraphicsTextureToken_NVN::GetTextureViewNVN() const { return mView; }

rstl::ncrc_ptr< CGraphicsTextureToken_NVN >
CGraphicsTextureToken_NVN::BuildTextureView(CGraphicsDevice_NVN& device, ETextureType type,
                                            const STextureViewDepthRange& layers,
                                            const STextureViewMipLevelRange& levels) const {
  rstl::ncrc_ptr< CGraphicsTextureToken_NVN > result =
      rstl::make_ncrc_ptr< CGraphicsTextureToken_NVN >();
  CGraphicsTextureToken_NVN& view = *result;
  const uchar firstLevel = uchar(levels.mFirst + mMipLevels.mFirst);
  const uchar numLevels = levels.mCount;
  const uint firstLayer = layers.mFirst + mDepth.mFirst;
  const uint numLayers = layers.mCount;
  uint width;
  uint height;
  NTextureUtil::compute_mip_dimension(mStorageWidth, mStorageHeight, firstLevel, width, height);
  view.SetData(type, mFormat, mMultiSample, width, height,
               STextureViewDepthRange(firstLayer, numLayers),
               STextureViewMipLevelRange(firstLevel, numLevels), mFullDepth, mFullMipLevels, x34_);

  const rstl::ncrc_ptr< IGraphicsPoolAlloc > memory = mTexture->GetMemory();
  if (memory.get() == nullptr) {
    return rstl::ncrc_ptr< CGraphicsTextureToken_NVN >();
  }
  NVNtextureBuilder builder;
  if (!SetupTextureBuilder(builder, mFlags, mType, mFormat, mMultiSample, mStorageWidth,
                           mStorageHeight, mFullDepth.mCount, mFullMipLevels.mCount)) {
    return rstl::ncrc_ptr< CGraphicsTextureToken_NVN >();
  }
  pfnc_nvnTextureViewSetTarget(&view.mView, GetTargetNVN(type));
  pfnc_nvnTextureViewSetLevels(&view.mView, firstLevel, numLevels);
  pfnc_nvnTextureViewSetLayers(&view.mView, int(firstLayer), int(numLayers));
  view.SetNVNData(device, builder, mStorageWidth, mStorageHeight);
  view.mTexture.reset(
      new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6)) NVNManaged::CTexture());
  if (!view.mTexture->Init(device, builder, memory)) {
    return rstl::ncrc_ptr< CGraphicsTextureToken_NVN >();
  }
  uint flags = 0;
  pfnc_nvnTextureBuilderSetWidth(&builder, int(width));
  pfnc_nvnTextureBuilderSetHeight(&builder, int(height));
  device.QueryTextureStatsFromBuilder(builder, view.mViewStorageSize, view.mViewStorageAlign,
                                      flags);
  if (!SetSampler(view.mSampler, device, mSampler->GetParams())) {
    return rstl::ncrc_ptr< CGraphicsTextureToken_NVN >();
  }
  if (!RegisterTexture(view)) {
    return rstl::ncrc_ptr< CGraphicsTextureToken_NVN >();
  }
  view.CacheBindingHandles(device);
  return result;
}

void CGraphicsTextureToken_NVN::CopyTexture(NVNcommandBuffer& commands,
                                            const CGraphicsTextureToken_NVN& from, uint fromLevel,
                                            uint fromLayer, CGraphicsTextureToken_NVN& to,
                                            uint toLevel, uint toLayer) {
  uint fromWidth = from.mWidth >> fromLevel;
  uint fromHeight = from.mHeight >> fromLevel;
  uint toWidth = to.mWidth >> toLevel;
  uint toHeight = to.mHeight >> toLevel;
  const NVNcopyRegion fromRegion =
      NVNUtil::build_copy_region(0, 0, fromLayer, fromWidth > 1 ? fromWidth : 1,
                                 fromHeight > 1 ? fromHeight : 1, 1);
  const NVNcopyRegion toRegion = NVNUtil::build_copy_region(
      0, 0, toLayer, toWidth > 1 ? toWidth : 1, toHeight > 1 ? toHeight : 1, 1);
  CopyTextureSubRegion(commands, from, fromLevel, fromRegion, to, toLevel, toRegion);
}

void CGraphicsTextureToken_NVN::CopyTextureSubRegion(NVNcommandBuffer& commands,
                                                     const CGraphicsTextureToken_NVN& from,
                                                     uint fromLevel,
                                                     const NVNcopyRegion& fromRegion,
                                                     CGraphicsTextureToken_NVN& to, uint toLevel,
                                                     const NVNcopyRegion& toRegion) {
  const NVNtextureView* fromView = &from.mView;
  NVNtextureView fromLevelView;
  if (fromLevel != 0) {
    pfnc_nvnTextureViewSetDefaults(&fromLevelView);
    CopyTextureView(fromLevelView, *fromView);
    pfnc_nvnTextureViewSetLevels(&fromLevelView, int(from.mMipLevels.mFirst + fromLevel), 1);
    fromView = &fromLevelView;
  }
  const NVNtextureView* toView = &to.mView;
  NVNtextureView toLevelView;
  if (toLevel != 0) {
    pfnc_nvnTextureViewSetDefaults(&toLevelView);
    CopyTextureView(toLevelView, *toView);
    // The first level of the texture it comes from, as the game has it.
    pfnc_nvnTextureViewSetLevels(&toLevelView, int(from.mMipLevels.mFirst + toLevel), 1);
    toView = &toLevelView;
  }
  pfnc_nvnCommandBufferCopyTextureToTexture(&commands, &from.mTexture->GetTexture(), fromView,
                                            &fromRegion, &to.mTexture->GetTexture(), toView,
                                            &toRegion, 0);
}

bool CGraphicsTextureToken_NVN::SaveZCullInformation(CGraphicsDeviceContext& context) {
  const NVNManaged::CTexture* const texture = mTexture.get();
  if (texture == nullptr) {
    return false;
  }
  CGraphicsDeviceContext_NVN& contextNVN = ToNVN(context);
  CGraphicsDevice_NVN& device = contextNVN.Device();
  if (!NTextureFormat::is_depth_format(mFormat)) {
    return false;
  }
  if (mZCullBackup.get() == nullptr) {
    const uint align = uint(device.GetInfo(NVNdeviceInfo(0x36)));
    const uint size = uint(pfnc_nvnTextureGetZCullStorageSize(&texture->GetTexture()));
    const rstl::ncrc_ptr< IGraphicsPoolAlloc > memory = CGraphicsPoolAllocator::Alloc(
        size, align, SGraphicsAllocCtx(kGMC_3, rstl::string_l("SaveRestoreBuffer")),
        SGraphicsPoolAttrs(kGMT_0, NVNUtil::get_mem_flags_for_no_cpu_access(size)));
    if (memory.get() == nullptr) {
      rs_nvn_error("Failed to allocate save/restore buffer memory\n");
      return false;
    }
    NVNbufferBuilder builder;
    pfnc_nvnBufferBuilderSetDefaults(&builder);
    rstl::single_ptr< NVNManaged::CBuffer > buffer(
        new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6)) NVNManaged::CBuffer());
    if (!buffer->Init(device, builder, memory, size)) {
      rs_nvn_error("Failed to init buffer for safe/restore backup.\n");
      return false;
    }
    mZCullBackup = rstl::move(buffer);
  }
  pfnc_nvnCommandBufferSaveZCullData(&contextNVN.Commands(), mZCullBackup->GetAddress(),
                                     mZCullBackup->GetSize());
  return true;
}

bool CGraphicsTextureToken_NVN::RestoreZCullInformation(CGraphicsDeviceContext& context) {
  const NVNManaged::CBuffer* const buffer = mZCullBackup.get();
  if (buffer == nullptr) {
    rs_nvn_error("Cannot perform zcull restore. No backup buffer created.\n");
    return false;
  }
  pfnc_nvnCommandBufferRestoreZCullData(&ToNVN(context).Commands(), buffer->GetAddress(),
                                        buffer->GetSize());
  return true;
}

void CGraphicsTextureToken_NVN::ShutdownResources_GraphicsThread() {
  if (mStreamingHandle != NTextureStreaming::kInvalidHandle) {
    NTextureStreaming::free_streaming_entry(mStreamingHandle);
    mStreamingHandle = NTextureStreaming::kInvalidHandle;
  }
}

void CGraphicsTextureToken_NVN::ShutdownResources_AnyThread() {
  CFrameDelayedKiller_NVN::AddTexture(rstl::move(mTexture));
  CFrameDelayedKiller_NVN::AddBuffer(rstl::move(mZCullBackup));
  CFrameDelayedKiller_NVN::AddPoolAlloc(mPhysicalMemory);
  mTexture.reset();
  mZCullBackup.reset();
  mPhysicalMemory = rstl::ncrc_ptr< IGraphicsPoolAlloc >();
  mMappingBuffer.Destroy();
  mSampler = rstl::rc_ptr< CGraphicsTextureSampler >();
  mStorageSize = 0;
  mStorageAlign = 0;
  if (mDescriptorId != -1) {
    CFrameDelayedKiller_NVN::AddTextureDescriptors(reinterpret_cast< const uint* >(&mDescriptorId),
                                                   1);
    mDescriptorId = -1;
  }
  mBlendLodLevel = 0xff;
}

void CGraphicsTextureToken_NVN::SetStreamingHandle(NTextureStreaming::THandle handle) {
  mStreamingHandle = handle;
}

void CGraphicsTextureToken_NVN::NotifyStreamingDataPresent(CGraphicsDevice_NVN& device) {
  IGraphicsPoolAlloc* const memory = mTexture->GetMemory().get();
  memory->Flush(0, memory->GetSize());
  pfnc_nvnTextureViewSetLevels(&mView, mFullMipLevels.mFirst, mFullMipLevels.mCount);
  const uint shift = uint(mMipLevels.mFirst - mFullMipLevels.mFirst);
  SetData(mType, mFormat, mMultiSample, mWidth << shift, mHeight << shift, mFullDepth,
          mFullMipLevels, mFullDepth, mFullMipLevels, 0);
  if (mDescriptorId != -1) {
    CFrameDelayedKiller_NVN::AddTextureDescriptors(reinterpret_cast< const uint* >(&mDescriptorId),
                                                   1);
    mDescriptorId = -1;
    RegisterTexture(*this);
    CacheBindingHandles(device);
  }
}

void CGraphicsTextureToken_NVN::NotifyStreamingBlendLodLevel(CGraphicsDevice_NVN& device,
                                                             uchar level) {
  mBlendLodLevel = level;
  CacheBindingHandles(device);
}

rstl::optional_object< uint > CGraphicsTextureToken_NVN::GetMappingRowPitch() const {
  if (mFlags & kTFN_Linear) {
    return mRowStride;
  }
  return GetRowPitch(mFormat, mWidth);
}

bool CGraphicsTextureToken_NVN::InitMappingBuffer(CGraphicsDevice_NVN& device) {
  if (mMappingBuffer.HasBuffer()) {
    return true;
  }
  mMappingBuffer.AddFlags(CGraphicsLockableBuffer_NVN::kF_Readable |
                          CGraphicsLockableBuffer_NVN::kF_Writable |
                          CGraphicsLockableBuffer_NVN::kF_Cached);
  const uint size = uint(mStorageSize);
  return mMappingBuffer.AllocBuffer(
      device, size, NVNUtil::TAccess(ushort(0x40)),
      SGraphicsAllocCtx(kGMC_3, rstl::string_l("MapTextureForWriteDiscard")),
      SGraphicsPoolAttrs(kGMT_0, NVNUtil::get_mem_flags_for_sequential_cpu_access(mStorageSize)),
      nullptr, size);
}

// The texture's copy for the processor is here as well: it needs the formats' row pitch.

CGraphicsTextureBufferToken_NVN::CGraphicsTextureBufferToken_NVN() : mMapType(-1) {}

CGraphicsTextureBufferToken_NVN::~CGraphicsTextureBufferToken_NVN() { Destroy(); }

void CGraphicsTextureBufferToken_NVN::Destroy() {
  if (mBuffer.get() != nullptr) {
    CFrameDelayedKiller_NVN::AddBuffer(rstl::move(mBuffer));
    mBuffer.reset();
  }
  mCommands.reset();
  mMapType = -1;
}

bool CGraphicsTextureBufferToken_NVN::BuildFromParams() {
  Destroy();
  return true;
}

inline void CGraphicsTextureBufferToken_NVN::Copy(
    const rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN >& commands,
    const CGraphicsTextureToken_NVN& texture, uint layer, uint width, uint height,
    ETextureFormat format, ETextureType type, uint rowPitch) {
  const NVNtexture* const textureNVN = texture.GetTextureNVN();
  const NVNcopyRegion region = NVNUtil::build_copy_region(0, 0, layer, width, height, 1);
  pfnc_nvnCommandBufferCopyTextureToBuffer(&commands->Commands(), textureNVN,
                                           &texture.GetTextureViewNVN(), &region,
                                           mBuffer->GetAddress(), 0);
  mMapping = STextureBufferMapping();
  mMapping.mWidth = width;
  mMapping.mHeight = height;
  mMapping.mFormat = format;
  mMapping.mType = type;
  mMapping.mRowPitch = rowPitch;
  mCommands = commands;
  mCommandsId = commands->GetCurrentId();
}

static inline ETextureType GetLayerType(ETextureType type) {
  return NTextureType::is_cube_texture_type(type) ? kTT_2D : type;
}

bool CGraphicsTextureBufferToken_NVN::CopyTextureToBuffer(
    CGraphicsDevice_NVN& device, const rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN >& commands,
    const CGraphicsTextureToken_NVN& texture) {
  const ETextureFormat format = texture.GetFormat();
  const uint width = texture.GetWidth();
  const uint height = texture.GetHeight();
  const ETextureType type = GetLayerType(texture.GetType());
  if (format == kTFmt_52) {
    return false;
  }
  const rstl::optional_object< uint > pitch = GetRowPitch(format, width);
  if (!pitch.valid() ||
      !InitCopyBuffer(device, texture.GetViewStorageSize(), texture.GetViewStorageAlign())) {
    return false;
  }
  Copy(commands, texture, 0, width, height, format, type, *pitch);
  return true;
}

bool CGraphicsTextureBufferToken_NVN::InitCopyBuffer(CGraphicsDevice_NVN& device, ulong size,
                                                     ulong align) {
  if (mBuffer.get() != nullptr && size <= mBuffer->GetSize() &&
      ulong(mBuffer->GetPointer()) % align == 0) {
    return true;
  }
  Destroy();
  const rstl::ncrc_ptr< IGraphicsPoolAlloc > memory = CGraphicsPoolAllocator::Alloc(
      size, align, SGraphicsAllocCtx(kGMC_3, rstl::string_l("CopyTextureToBuffer")),
      SGraphicsPoolAttrs(kGMT_0, NVNUtil::get_mem_flags_for_sequential_cpu_access(size)));
  if (memory.get() == nullptr) {
    return false;
  }
  NVNbufferBuilder builder;
  pfnc_nvnBufferBuilderSetDefaults(&builder);
  mBuffer.reset(
      new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6)) NVNManaged::CBuffer());
  return mBuffer->Init(device, builder, memory, size);
}

bool CGraphicsTextureBufferToken_NVN::CopyTextureToBuffer(
    CGraphicsDevice_NVN& device, const rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN >& commands,
    const CGraphicsTextureToken_NVN& texture, uint level, uint layer) {
  const ETextureFormat format = texture.GetFormat();
  const uint fullWidth = texture.GetWidth();
  const uint fullHeight = texture.GetHeight();
  const ETextureType type = GetLayerType(texture.GetType());
  const uint width = fullWidth >> level > 1 ? fullWidth >> level : 1;
  const uint height = fullHeight >> level > 1 ? fullHeight >> level : 1;
  if (format == kTFmt_52) {
    return false;
  }
  const rstl::optional_object< uint > pitch = GetRowPitch(format, width);
  if (!pitch.valid()) {
    return false;
  }
  const int formatNVN = skFormats[format].mFormatNVN;
  NVNtextureBuilder builder;
  pfnc_nvnTextureBuilderSetDefaults(&builder);
  pfnc_nvnTextureBuilderSetSize3D(&builder, int(width), int(height), 1);
  pfnc_nvnTextureBuilderSetTarget(&builder, GetTargetNVN(type));
  pfnc_nvnTextureBuilderSetFormat(&builder, formatNVN);
  pfnc_nvnTextureBuilderSetLevels(&builder, 1);
  ulong size = 0;
  ulong align = 0;
  uint flags = 0;
  device.QueryTextureStatsFromBuilder(builder, size, align, flags);
  if (!InitCopyBuffer(device, size, align)) {
    return false;
  }
  Copy(commands, texture, layer, width, height, format, type, *pitch);
  return true;
}

void CGraphicsTextureBufferToken_NVN::InitForTexture(const CGraphicsTextureToken& texture) {
  const CGraphicsTextureToken_NVN& textureNVN =
      static_cast< const CGraphicsTextureToken_NVN& >(texture);
  InitCopyBuffer(*CGraphicsServerDevice::NVN_Device(), textureNVN.GetViewStorageSize(),
                 textureNVN.GetViewStorageAlign());
}

bool CGraphicsTextureBufferToken_NVN::HasPendingTransfer() const {
  return mCommands.get() != nullptr && mCommandsId.valid() &&
         mCommandsId->mValue > mCommands->GetCompletedId().mValue;
}

bool CGraphicsTextureBufferToken_NVN::Map(CGraphicsDeviceContext&,
                                          CGraphicsTextureBufferToken::EMapType type,
                                          STextureBufferMapping& mapping) {
  if (CGraphicsTextureBufferToken_NVN::HasPendingTransfer()) {
    return false;
  }
  void* const data = mBuffer->GetPointer();
  if (data == nullptr) {
    return false;
  }
  mapping = mMapping;
  mapping.mData = data;
  mMapType = type;
  return true;
}

void CGraphicsTextureBufferToken_NVN::Unmap(CGraphicsDeviceContext&) { mMapType = -1; }

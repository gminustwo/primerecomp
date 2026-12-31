#pragma once

#include "Kyoto/Graphics/CGraphicsLockableBuffer_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsPoolAllocator.hpp"
#include "Kyoto/Graphics/CGraphicsTextureSampler_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Graphics/NTextureStreaming.hpp"
#include "Kyoto/Graphics/NVNManaged.hpp"
#include "nvn/nvn.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsDevice_NVN;

// Three ways to make a texture of memory that is there already. The fields' names are guesses.
struct SGraphicsTextureLoadContext_NVN {
  SGraphicsTextureLoadContext_NVN();

  ETextureType mType;
  EMultiSample mMultiSample;
  uint mWidth;
  uint mHeight;
  uint mDepth;
  ETextureFormat mFormat;
  SBuildTextureSamplerParams mSampler;
  uint mFirstLevel; // the bigger ones come later
  uint mLevels;
  rstl::vector< uint > mMipSizes;
  rstl::ncrc_ptr< IGraphicsPoolAlloc > mMemory;
};
CHECK_SIZEOF(SGraphicsTextureLoadContext_NVN, 0x70);
CHECK_OFFSETOF(SGraphicsTextureLoadContext_NVN, mFirstLevel, 0x48);

struct SGraphicsTextureSparseTileContext_NVN {
  SGraphicsTextureSparseTileContext_NVN();

  ETextureType mType;
  EMultiSample mMultiSample;
  uint mWidth;
  uint mHeight;
  uint mDepth;
  ETextureFormat mFormat;
  SBuildTextureSamplerParams mSampler;
  uint mLevels;
  rstl::vector< uint > mMipSizes;
  rstl::ncrc_ptr< IGraphicsPoolAlloc > mVirtualMemory;
  rstl::ncrc_ptr< IGraphicsPoolAlloc > mPhysicalMemory;
};
CHECK_SIZEOF(SGraphicsTextureSparseTileContext_NVN, 0x80);

struct SGraphicsTextureDisplayContext_NVN {
  SGraphicsTextureDisplayContext_NVN();

  uint mWidth;
  uint mHeight;
  ETextureFormat mFormat;
  SBuildTextureSamplerParams mSampler;
};
CHECK_SIZEOF(SGraphicsTextureDisplayContext_NVN, 0x3c);

class CGraphicsTextureToken_NVN : public CGraphicsTextureToken {
public:
  // Bits of x34_, the last parameter of SetData and of SBuildTextureParams.
  enum ECpuAccess { kCA_Read = 1, kCA_Write = 2 };

  CGraphicsTextureToken_NVN();
  ~CGraphicsTextureToken_NVN() override;
  bool Map(CGraphicsDeviceContext& context, CGraphicsTextureToken::EMapType type,
           STextureMapping& mapping) override;
  void Unmap(CGraphicsDeviceContext& context) override;
  void UpdateFromMemory(CGraphicsDeviceContext& context, const uchar* data, uint x1, uint size,
                        uint x3, uint layer, const CAABox3i& box) override;
  const rstl::rc_ptr< CGraphicsTextureSampler >& GetDefaultSampler() const override;
  const SSparseTextureTileLayout* GetSparseTileLayout() const override;
  bool MapVirtualTiles(CGraphicsDeviceContext& context,
                       rstl::memory_array< const SVirtualTextureMappingRequest > tiles) override;
  bool RebuildFromExistingAllocation(CGraphicsDevice& device, CGraphicsDeviceContext& context,
                                     const CGraphicsTextureToken& other,
                                     const SBuildTextureParams& params) override;
  bool SaveZCullInformation(CGraphicsDeviceContext& context) override;
  bool RestoreZCullInformation(CGraphicsDeviceContext& context) override;

  void Destroy();
  bool BuildFromParams(CGraphicsDevice_NVN& device, NVNcommandBuffer& commands,
                       const SBuildTextureParams& params,
                       const rstl::ncrc_ptr< IGraphicsPoolAlloc >& memory);
  bool BuildFromContext(CGraphicsDevice_NVN& device, SGraphicsTextureLoadContext_NVN& context);
  bool BuildForSparseTile(CGraphicsDevice_NVN& device,
                          const SGraphicsTextureSparseTileContext_NVN& context);
  bool BuildForDisplay(CGraphicsDevice_NVN& device,
                       const SGraphicsTextureDisplayContext_NVN& context);
  // The memory must have room for it.
  bool ResizeWithExistingAllocation(CGraphicsDevice_NVN& device, uint width, uint height);
  // Some layers and sizes of this texture as one of their own. None when it can't.
  rstl::ncrc_ptr< CGraphicsTextureToken_NVN >
  BuildTextureView(CGraphicsDevice_NVN& device, ETextureType type,
                   const STextureViewDepthRange& layers,
                   const STextureViewMipLevelRange& levels) const;
  bool MapVirtualTiles(rstl::memory_array< const SVirtualTextureMappingRequest > tiles);

  static void CopyTexture(NVNcommandBuffer& commands, const CGraphicsTextureToken_NVN& from,
                          uint fromLevel, uint fromLayer, CGraphicsTextureToken_NVN& to,
                          uint toLevel, uint toLayer);
  static void CopyTextureSubRegion(NVNcommandBuffer& commands,
                                   const CGraphicsTextureToken_NVN& from, uint fromLevel,
                                   const NVNcopyRegion& fromRegion, CGraphicsTextureToken_NVN& to,
                                   uint toLevel, const NVNcopyRegion& toRegion);

  void SetStreamingHandle(NTextureStreaming::THandle handle);
  void NotifyStreamingDataPresent(CGraphicsDevice_NVN& device);
  void NotifyStreamingBlendLodLevel(CGraphicsDevice_NVN& device, uchar level);

  NVNtexture* TextureNVN(); // null before there is one
  const NVNtexture* GetTextureNVN() const;
  NVNtextureView& TextureViewNVN();
  const NVNtextureView& GetTextureViewNVN() const;

  inline bool HasTexture() const { return mTexture.get() != nullptr; }
  inline ulong GetTextureHandle() const { return mTextureHandle; }
  inline ulong GetImageHandle() const { return mImageHandle; }
  inline int GetDescriptorId() const { return mDescriptorId; }
  inline void SetDescriptorId(int id) { mDescriptorId = id; }
  inline uchar GetBlendLodLevel() const { return mBlendLodLevel; }
  inline ulong GetStorageSize() const { return mStorageSize; }
  inline ulong GetStorageAlign() const { return mStorageAlign; }
  inline ulong GetViewStorageSize() const { return mViewStorageSize; }
  inline ulong GetViewStorageAlign() const { return mViewStorageAlign; }
  inline const rstl::ncrc_ptr< IGraphicsPoolAlloc >& GetPhysicalMemory() const {
    return mPhysicalMemory;
  }

private:
  static bool SetupTextureBuilder(NVNtextureBuilder& builder, uint flags, ETextureType type,
                                  ETextureFormat format, EMultiSample multiSample, uint width,
                                  uint height, uint depth, uint levels);

  bool MapTextureForRead(CGraphicsDevice_NVN& device, NVNcommandBuffer& commands,
                         STextureMapping& mapping);
  bool MapTextureForWriteDiscard(CGraphicsDevice_NVN& device, STextureMapping& mapping);
  bool FinishReadUnmapping();
  bool FinishedWriteDiscardUnmapping(NVNcommandBuffer& commands);
  bool InitMappingBuffer(CGraphicsDevice_NVN& device);
  rstl::optional_object< uint > GetMappingRowPitch() const;

  void SetNVNData(CGraphicsDevice_NVN& device, NVNtextureBuilder& builder, uint width, uint height);
  void CacheBindingHandles(const CGraphicsDevice_NVN& device);
  void ShutdownResources_GraphicsThread();
  void ShutdownResources_AnyThread();

  inline uint GetSamplerId() const {
    const CGraphicsTextureSampler_NVN& sampler =
        static_cast< const CGraphicsTextureSampler_NVN& >(*mSampler);
    return mBlendLodLevel != 0xff ? sampler.GetBiasedId(mBlendLodLevel) : sampler.GetId();
  }

  rstl::single_ptr< NVNManaged::CTexture > mTexture;
  NVNtextureView mView;
  ulong mTextureHandle; // for the shaders, with the sampler; ~0 before there is one
  ulong mImageHandle;
  int mDescriptorId; // -1 until it has one
  ulong mStorageSize;
  ulong mStorageAlign;
  ulong mViewStorageSize; // the same but for a view of another texture
  ulong mViewStorageAlign;
  uint mFlags; // NVN's
  rstl::rc_ptr< CGraphicsTextureSampler > mSampler;
  SSparseTextureTileLayout mTileLayout;
  rstl::ncrc_ptr< IGraphicsPoolAlloc > mPhysicalMemory; // when the texture's own is only virtual
  uint mStorageWidth;
  uint mStorageHeight;
  uint mRowStride; // only of linear textures
  CGraphicsLockableBuffer_NVN mMappingBuffer;
  int mMapType; // EMapType, -1 when it isn't mapped
  rstl::single_ptr< NVNManaged::CBuffer > mZCullBackup;
  NTextureStreaming::THandle mStreamingHandle;
  uchar mBlendLodLevel; // which of the sampler's levels of detail, 0xff: its own

  friend class CGraphicsTextureLoadContext_NVN;
  friend struct SGraphicsTextureTokenLayout_NVN;
};
struct SGraphicsTextureTokenLayout_NVN {
  CHECK_OFFSETOF(CGraphicsTextureToken_NVN, mDescriptorId, 0x60);
  CHECK_OFFSETOF(CGraphicsTextureToken_NVN, mSampler, 0x90);
  CHECK_OFFSETOF(CGraphicsTextureToken_NVN, mPhysicalMemory, 0xb0);
  CHECK_OFFSETOF(CGraphicsTextureToken_NVN, mMappingBuffer, 0xd0);
  CHECK_OFFSETOF(CGraphicsTextureToken_NVN, mZCullBackup, 0x150);
};
CHECK_SIZEOF(CGraphicsTextureToken_NVN, 0x160);

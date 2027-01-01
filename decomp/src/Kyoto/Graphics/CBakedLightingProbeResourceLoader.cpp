#include "Kyoto/Graphics/CBakedLightingProbeResourceLoader.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/FileSystem/NGameFile.hpp"
#include "Kyoto/Graphics/CBakedLightingUniformProbeStorage.hpp"
#include "Kyoto/Graphics/CGraphicsPoolAllocator.hpp"
#include "Kyoto/Graphics/CGraphicsTextureLoadContext.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken_NVN.hpp"
#include "Kyoto/Graphics/NProbeResourceFormat.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Graphics/NVNUtil.hpp"
#include "Kyoto/IResourceReader.hpp"
#include "Kyoto/NAssetTypesList.hpp"
#include "Kyoto/Streams/CBufferedCompression.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"

// The two contexts' names aren't known (the second one's memory is called after the first).
class CBakedLightingProbeLoadContext {
public:
  struct STile {
    inline STile(CInputStream& in)
    : mTexture(in), mTile(in), mLayer(NLightProbe::EProbeNonlinearGPUTextureLayer(in.ReadUint32())) {}

    NTextureFormat::SMetaData mTexture;
    CVector3i mTile;
    NLightProbe::EProbeNonlinearGPUTextureLayer mLayer;
  };
  CHECK_SIZEOF(STile, 0x70);

  CBakedLightingProbeLoadContext()
  : mReadAlignment(1), mSpacing(CVector3f::skOneVector), mMin(0, 0, 0), mMax(0, 0, 0) {}
  virtual ~CBakedLightingProbeLoadContext();
  // Whether they worked.
  virtual bool AllocateResources() = 0;
  virtual bool BuildTextures() = 0;

  CObjectTag mTag;
  uint mReadAlignment;
  NProbeResourceFormat::SMetaData mMetaData;
  rstl::vector< void* > mTexels; // where each tile's are unpacked to
  rstl::vector< ulong > mTexelSizes;
  CVector3f mSpacing;
  CBakedLightingUniformProbeGridIndex mMin;
  CBakedLightingUniformProbeGridIndex mMax;
  rstl::vector< STile > mTiles;
  rstl::vector< NTextureFormat::STextureHeader > mHeaders;
  rstl::vector< rstl::ncrc_ptr< CGraphicsTextureToken > > mTextures;
};
CHECK_SIZEOF(CBakedLightingProbeLoadContext, 0xd0);

class CBakedLightingProbeLoadContext_NVN final : public CBakedLightingProbeLoadContext {
public:
  inline CBakedLightingProbeLoadContext_NVN() {}
  ~CBakedLightingProbeLoadContext_NVN() override;
  bool AllocateResources() override;
  bool BuildTextures() override;

private:
  rstl::vector< rstl::ncrc_ptr< IGraphicsPoolAlloc > > mMemory;
};
CHECK_SIZEOF(CBakedLightingProbeLoadContext_NVN, 0xe0);

CBakedLightingProbeResourceLoader::CBakedLightingProbeResourceLoader() : mStep(0), mSize(0) {}

CBakedLightingProbeResourceLoader::~CBakedLightingProbeResourceLoader() {}

CFactoryFnReturn CBakedLightingProbeResourceLoader::LoadObject(const CObjectTag& tag, IResourceReader& reader,
                                                               IObjectStore*, rstl::optional_object< float > seconds) {
  const CStopwatch watch;
  while (has_time_remaining(watch, seconds)) {
    switch (mStep) {
    case 0: {
      mContext = rstl::ncrc_ptr< CBakedLightingProbeLoadContext >(
          rstl::make_ncrc_ptr< CBakedLightingProbeLoadContext_NVN >());
      mContext->mTag = tag;
      mContext->mReadAlignment = reader.GetReadAlignment();
      const uchar* const metaData = reader.GetMetaData();
      CMemoryInStream in(metaData, reader.GetMetaDataSize());
      NProbeResourceFormat::SMetaData::PeekVersion(in);
      mContext->mMetaData = NProbeResourceFormat::SMetaData(in);
      mSize = reader.GetResourceUncompressedSize();
      mData.reset(static_cast< uchar* >(CMemory::Alloc(mSize, IAllocator::kHI_Aligned, IAllocator::kSC_Default,
                                                       mContext->mReadAlignment, "NA", "uint8_t")));
      mRequest = reader.AsyncRead(mData.get(), mSize);
      ++mStep;
      break;
    }
    case 1:
      if (!mRequest->IsComplete()) {
        return CFactoryFnReturn();
      }
      ++mStep;
      break;
    case 2: {
      CMemoryInStream in(mData.get(), mSize);
      if (!ProcessCoreDataStream(in)) {
        return CFactoryFnReturn();
      }
      ++mStep;
      break;
    }
    case 3:
      mContext->AllocateResources();
      ++mStep;
      break;
    case 4:
      for (int i = 0; i < mContext->mTiles.size(); ++i) {
        const NTextureFormat::SCompressedBufferInfo& info = mContext->mTiles[i].mTexture.mBuffers[0];
        CBufferedCompression::DecompressBuffer(mData.get() + (mContext->mMetaData.mDataOffsets[i] + info.mOffset),
                                               info.mSize, static_cast< uchar* >(mContext->mTexels[i]),
                                               info.mDestSize);
      }
      ++mStep;
      break;
    case 5:
      mContext->BuildTextures();
      ++mStep;
      break;
    case 6: {
      const CBakedLightingUniformProbeGridMetadata metadata(mContext->mSpacing, mContext->mMin, mContext->mMax);
      rstl::vector< SBakedLightingProbeLayerPhysicalTile > tiles;
      tiles.reserve(mContext->mTiles.size());
      for (int i = 0; i < mContext->mTiles.size(); ++i) {
        const CBakedLightingProbeLoadContext::STile& from = mContext->mTiles[i];
        SBakedLightingProbeLayerPhysicalTile tile;
        tile.mTile = from.mTile;
        tile.mLayer = from.mLayer;
        tile.mTexture = mContext->mTextures[i];
        tiles.push_back(tile);
      }
      CBakedLightingUniformProbeStorageData* const data =
          NEW CBakedLightingUniformProbeStorageData(metadata, rstl::move(tiles));
      return CFactoryFnReturn(
          rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CBakedLightingUniformProbeStorageData >(data)));
    }
    default:
      break;
    }
  }
  return CFactoryFnReturn();
}

bool CBakedLightingProbeResourceLoader::ProcessCoreDataStream(CInputStream& in) {
  CBakedLightingProbeLoadContext& context = *mContext;
  const CMemory::CScopedAllocatorPusher allocator(context.mTag.GetAllocator(), context.mTag.GetTypeRef(),
                                                  context.mTag.GetId(), context.mTag.GetRequester());
  const CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  const CFormDescriptor form(in);
  NAssetTypesList::query_asset_type_info_by_type('LTPB');
  const CChunkDescriptor headChunk(in);
  in.ReadUint32();
  in.ReadUint32();
  mContext->mSpacing = CVector3f(in);
  mContext->mMin = CBakedLightingUniformProbeGridIndex(in);
  mContext->mMax = CBakedLightingUniformProbeGridIndex(in);
  const CChunkDescriptor tileChunk(in);
  CBakedLightingProbeLoadContext& to = *mContext;
  to.mTiles.reserve(to.mMetaData.mTileOffsets.size());
  to.mHeaders.reserve(to.mMetaData.mTileOffsets.size());
  for (const ulong offset : to.mMetaData.mTileOffsets) {
    in.SkipAhead(offset - in.GetReadPosition());
    to.mTiles.push_back(CBakedLightingProbeLoadContext::STile(in));
    NTextureFormat::STextureHeader header;
    if (!NTextureLoadContext::read_core_texture_header(in, to.mTag, &header)) {
      return false;
    }
    to.mHeaders.push_back(rstl::move(header));
  }
  return true;
}

bool CBakedLightingProbeResourceLoader::UnloadObject(IObj* object, rstl::optional_object< float > seconds) {
  if (object == nullptr) {
    return true;
  }
  const CStopwatch watch;
  while (has_time_remaining(watch, seconds)) {
    if (mStep != 1) {
      mContext = rstl::ncrc_ptr< CBakedLightingProbeLoadContext >();
      mRequest = rstl::ncrc_ptr< CFileSystemRequest >();
      delete object;
      return true;
    }
    NGameFile::cancel_read_request(mRequest);
    ++mStep;
  }
  return true;
}

CBakedLightingProbeLoadContext_NVN::~CBakedLightingProbeLoadContext_NVN() {}

bool CBakedLightingProbeLoadContext_NVN::AllocateResources() {
  const CMemory::CScopedAllocatorPusher allocator(mTag.GetAllocator(), mTag.GetTypeRef(), mTag.GetId(),
                                                  mTag.GetRequester());
  const CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  mMemory.reserve(mTiles.size());
  mTexels.reserve(mTiles.size());
  mTexelSizes.reserve(mTiles.size());
  for (const STile& tile : mTiles) {
    rstl::ncrc_ptr< IGraphicsPoolAlloc > memory;
    const uint alignment = tile.mTexture.mAlignment;
    memory = CGraphicsPoolAllocator::Alloc(
        tile.mTexture.mGpuSize, alignment < mReadAlignment ? mReadAlignment : alignment,
        SGraphicsAllocCtx(kGMC_3, rstl::string_l("CBakedLightingProbeLoadContext-Physical")),
        SGraphicsPoolAttrs(kGMT_1, NVNUtil::get_mem_flags_for_physical_memory_pool()));
    mMemory.push_back(memory);
    mTexels.push_back(mMemory.back()->GetPointer());
    mTexelSizes.push_back(mMemory.back()->GetSize());
  }
  return true;
}

bool CBakedLightingProbeLoadContext_NVN::BuildTextures() {
  mTextures.reserve(mHeaders.size());
  for (int i = 0; i < mHeaders.size(); ++i) {
    SGraphicsTextureSparseTileContext_NVN context;
    NTextureLoadContext::init_load_context_nvn(mHeaders[i], rstl::ncrc_ptr< IGraphicsPoolAlloc >(), mMemory[i],
                                               &context);
    CGraphicsTextureToken* const texture =
        NTextureLoadContext::build_texture(context, mTag, IAllocator::ECategory(1));
    if (texture == nullptr) {
      return false;
    }
    mTextures.push_back(rstl::ncrc_ptr< CGraphicsTextureToken >(texture));
  }
  return true;
}

CBakedLightingProbeLoadContext::~CBakedLightingProbeLoadContext() {}

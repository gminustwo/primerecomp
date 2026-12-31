#include "Kyoto/Graphics/CGraphicsModelLoadUtil.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsIndexBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsModelLoadContext.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsTextureLoadContext.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsTokenFactory.hpp"
#include "Kyoto/Graphics/CMaterialCache.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CTextureResourceLoader.hpp"
#include "Kyoto/Graphics/NGraphicsColors.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CLayeredTextureData.hpp"
#include "Kyoto/Materials/CMaterialColorData.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/NGraphicsMaterial.hpp"
#include "Kyoto/Materials/NMaterialFormat.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CVector4i.hpp"
#include "Kyoto/Streams/CBufferedCompression.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "rstl/string.hpp"

// A texture that lies in the model's file itself.
static inline rstl::ncrc_ptr< CGraphicsTextureToken > load_texture(CInputStream& in, const CObjectId& requester) {
  const NTextureFormat::SMetaData metaData(in);
  const CChunkDescriptor headChunk(in);
  const NTextureFormat::STextureHeader header(in);
  const CChunkDescriptor dataChunk(in);
  const NTextureFormat::SCompressedBufferInfo& buffer = metaData.mBuffers[0];
  rstl::single_ptr< uchar > data(static_cast< uchar* >(
      CMemory::Alloc(buffer.mSize, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8")));
  in.ReadBytes(data.get(), buffer.mSize);

  const rstl::ncrc_ptr< CGraphicsTextureLoadContext > context = CTextureResourceLoader::BuildLoadContext();
  SGraphicsTextureLoadData& load = context->mLoad;
  load.mTag = NTextureFormat::build_texture_tag(CObjectId::Invalid(), requester);
  load.mReadAlignment = 8;
  load.mMetaData = metaData;
  load.mBuffers.resize(1, SGraphicsLoadBuffer());
  load.mBuffers[0].mData = nullptr;
  load.mBuffers[0].mSize = buffer.mDestSize;
  load.mBuffers[0].mSourceOffset = 0;
  load.mBuffers[0].mSourceSize = buffer.mSize;
  context->AllocateResources_AnyThread();
  for (const SGraphicsLoadBuffer& item : load.mBuffers) {
    CBufferedCompression::DecompressBuffer(data.get() + item.mSourceOffset, item.mSourceSize, item.mData, item.mSize);
  }
  context->BuildTextureResource_AnyThread(header, context->mToken);
  return rstl::ncrc_ptr< CGraphicsTextureToken >(context->mToken.release());
}

[[gnu::noinline]] static rstl::single_ptr< CMaterialInstanceData >
load_material_data(CInputStream& in, IObjectStore& store, const CObjectId& requester, const CGuid& type,
                   TMaterialFlags flags) {
  const uint count = in.ReadUint32();
  for (uint i = 0; i < count; ++i) {
    in.Get< EMaterialDataId >();
    in.Get< EMaterialDataType >();
  }
  CMaterialInstanceDataBuilder builder;
  for (uint i = 0; i < count; ++i) {
    const EMaterialDataId id = in.Get< EMaterialDataId >();
    switch (in.Get< EMaterialDataType >()) {
    case kMDT_TXTR: {
      const CObjectId textureId(in);
      const TToken< CGraphicsTextureToken > texture(
          store.GetObj(CObjectTag(__builtin_bswap32(NTextureFormat::k4CC_TextureAsset.GetValue()), textureId, requester,
                                  nullptr)));
      const STextureUsageInfo usage(in);
      builder.AddTextureToken(id, TCachedToken< CGraphicsTextureToken >(texture), usage);
      break;
    }
    case kMDT_COLR:
      builder.AddColor(id, CColor4f(in));
      break;
    case kMDT_SCLR:
      builder.AddFloat(id, in.ReadReal32());
      break;
    case kMDT_CPLX:
      if (id == kMDI_BCRL || id == kMDI_MTLL || id == kMDI_NRML) {
        builder.EmplaceComplexData< CLayeredTextureData >(id, requester, store, in);
      } else if (id >= kMDI_CBUF && id <= kMDI_TCH5) {
        in.ReadUint32();
        builder.AddTextureRaw(id, load_texture(in, requester));
      }
      break;
    case kMDT_INT4:
      builder.AddInt4(id, CVector4i(in));
      break;
    case kMDT_MAT4:
      builder.AddMatrix4(id, CMatrix4f(in));
      break;
    default:
      break;
    }
  }
  return builder.Finalize(type, flags);
}

static inline TToken< NMaterialFormat::CMaterialResourceToken > get_material(IObjectStore& store,
                                                                             const CObjectTag& tag) {
  const CToken material = store.GetObj(tag);
  return TToken< NMaterialFormat::CMaterialResourceToken >(material);
}

void CGraphicsModelLoadUtil::LoadMaterialCache(CMaterialCache& cache, CInputStream& in, IObjectStore& store,
                                               const CObjectId& requester, const CAABox& bounds) {
  const CChunkDescriptor chunk(in);
  rstl::single_ptr< CMaterialInstanceData > shared =
      load_material_data(in, store, requester, skUnknownMaterialId, TMaterialFlags());
  const int count = in.ReadInt32();
  CMaterialCache::TMaterials materials;
  materials.reserve(count);
  bool backlit = false;
  for (int i = 0; i < count; ++i) {
    const rstl::string name(in);
    const CGuid materialId(in);
    const CGuid type(in);
    const TMaterialFlags flags(in.ReadUint32());
    const uint materialSetHash = in.ReadUint32();
    NMaterialInstance::TTraits traits;
    for (uint left = in.ReadUint32(); left != 0; --left) {
      traits.Set(in.Get< NMaterialInstance::ETrait >(), true);
    }
    rstl::vector< NMaterialInstance::CVariableDesc > variables(in);
    rstl::single_ptr< CMaterialInstanceData > data = load_material_data(in, store, requester, type, flags);
    materials.emplace_back(rstl::move(data), CMaterialInstanceData_NoData(type, TMaterialFlags()),
                           get_material(store, NMaterialFormat::build_tag(CObjectId(materialId), requester)),
                           rstl::move(variables), materialSetHash, traits, ECullMode(0xff), EBlendMode(-1));
    backlit |= traits.Has(NMaterialInstance::kT_5);
  }

  CMaterialCache::TSharedData all;
  if (shared.get() != nullptr) {
    all.emplace_back(rstl::move(shared));
  }
  if (backlit) {
    // From the height in the model to where it is between its lowest and highest point.
    const float height = bounds.GetMaxPoint().GetY() - bounds.GetMinPoint().GetY();
    const float scale = height > 1.1920929e-07f ? 1.0f / height : 1.0f;
    all.emplace_back(rstl::single_ptr< CMaterialInstanceData >(NEW TMaterialInstanceData_TypedSingle< CMaterialColorData >(
        skUnknownMaterialId, TMaterialFlags(), kMDI_BKLB,
        CColor4f(bounds.GetMinPoint().GetY(), bounds.GetMaxPoint().GetY(), scale,
                 scale * -bounds.GetMinPoint().GetY()))));
  }
  cache = CMaterialCache(rstl::move(all), rstl::move(materials));
}

void CGraphicsModelLoadUtil::AllocateResources_Generic(SGraphicsModelLoadData& load) {
  for (int i = 0; i < load.mVertexBuffers.size(); ++i) {
    load.mVertexBuffers[i].mData =
        static_cast< uchar* >(CMemory::Alloc(load.mVertexBuffers[i].mSize, IAllocator::kHI_Aligned,
                                             IAllocator::kSC_Default, load.mReadAlignment, "NA", "uint8"));
  }
  for (int i = 0; i < load.mIndexBuffers.size(); ++i) {
    load.mIndexBuffers[i].mData =
        static_cast< uchar* >(CMemory::Alloc(load.mIndexBuffers[i].mSize, IAllocator::kHI_Aligned,
                                             IAllocator::kSC_Default, load.mReadAlignment, "NA", "uint8"));
  }
}

void CGraphicsModelLoadUtil::CleanupResources_Generic(SGraphicsModelLoadData& load) {
  for (int i = load.mIndexBuffers.size() - 1; i >= 0; --i) {
    if (load.mIndexBuffers[i].mData != nullptr) {
      delete load.mIndexBuffers[i].mData;
      load.mIndexBuffers[i].mData = nullptr;
    }
  }
  for (int i = load.mVertexBuffers.size() - 1; i >= 0; --i) {
    if (load.mVertexBuffers[i].mData != nullptr) {
      delete load.mVertexBuffers[i].mData;
      load.mVertexBuffers[i].mData = nullptr;
    }
  }
}

void CGraphicsModelLoadUtil::LoadNormalIndexBuffers_Generic(CInputStream& in, SGraphicsModelLoadData& load,
                                                            TIndexBuffers& buffers) {
  const CChunkDescriptor chunk(in);
  const uint count = in.ReadUint32();
  const bool transfer = should_transfer_load_memory_ownership();
  buffers.clear();
  buffers.reserve(count);
  for (uint i = 0; i < count; ++i) {
    SBuildIndexBufferParams params;
    params.mDataType = uchar(in.ReadUint32());
    SGraphicsLoadBuffer& buffer = load.mIndexBuffers[i];
    params.mData = rstl::auto_ptr< uchar >(buffer.mData, transfer && buffer.mData != nullptr);
    params.mSize = buffer.mSize;
    params.mType = kBT_0;
    if (params.mData.owns()) {
      buffer.mData = nullptr;
    }
    const rstl::ncrc_ptr< CGraphicsIndexBufferToken > token = CGraphicsTokenFactory::BuildIndexBufferToken();
    if (!CGraphicsServerDevice::BuildIndexBufferResource(*token, params)) {
      return;
    }
    buffers.push_back(rstl::ncrc_ptr< CGraphicsIndexBufferToken >(token));
  }
}

void CGraphicsModelLoadUtil::LoadVertexBuffers_Generic(CInputStream& in, SGraphicsModelLoadData& load,
                                                       TVertexBuffers& buffers,
                                                       SBuildVertexBufferParams::ECPUAccess access) {
  const CChunkDescriptor chunk(in);
  const uint count = in.ReadUint32();
  const bool transfer = should_transfer_load_memory_ownership();
  buffers.clear();
  buffers.reserve(count);
  uint next = 0;
  for (uint i = 0; i < count; ++i) {
    SBuildVertexBufferParams params;
    params.mVertexCount = in.ReadUint32();
    params.mComponents = TVertexDataComponents(in);
    params.x24_ = access;
    params.mBuffers.reserve(in.ReadUint8());
    for (int j = 0; j < params.mBuffers.capacity(); ++j, ++next) {
      SGraphicsLoadBuffer& buffer = load.mVertexBuffers[next];
      params.mBuffers.push_back(SVertexDataBuffer(
          j, kBT_0, rstl::auto_ptr< uchar >(buffer.mData, transfer && buffer.mData != nullptr), buffer.mSize));
      if (params.mBuffers.back().mData.owns()) {
        buffer.mData = nullptr;
      }
    }
    const rstl::ncrc_ptr< CGraphicsVertexBufferToken > token = CGraphicsTokenFactory::BuildVertexBufferToken();
    if (!CGraphicsServerDevice::BuildVertexBufferResource(*token, params)) {
      return;
    }
    buffers.push_back(rstl::ncrc_ptr< CGraphicsVertexBufferToken >(token));
  }
}

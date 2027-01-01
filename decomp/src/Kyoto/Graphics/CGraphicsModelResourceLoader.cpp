#include "Kyoto/Graphics/CGraphicsModelResourceLoader.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/CStoreManager.hpp"
#include "Kyoto/FileSystem/NGameFile.hpp"
#include "Kyoto/Graphics/CGraphicsModelLoadUtil.hpp"
#include "Kyoto/Graphics/CMaterialCache.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/IResourceReader.hpp"
#include "Kyoto/Streams/CBufferedCompression.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "rstl/algorithm.hpp"

[[gnu::noinline]] static void read_mesh_range(CInputStream& in, const rstl::vector< ushort >& numbers,
                                              rstl::memory_array< const ushort >& range) {
  const uint first = in.ReadUint32();
  const uint count = in.ReadUint32();
  range = rstl::memory_array< const ushort >(numbers.data() + first, count);
}

[[gnu::noinline]] static void read_meshes(SMeshLoadInformation& info, CInputStream& in) {
  info.mMeshes = rstl::vector< CRenderMesh >(in);
  const int count = info.mMeshes.size();
  info.mMeshClasses.resize_uninitialized((count + 3) / 4);
  in.Get(info.mMeshClasses.data(), (count + 3) / 4, CInputStream::kRA_Advance);
  info.mTwoSidedMeshes.resize_uninitialized((count + 7) / 8);
  in.Get(info.mTwoSidedMeshes.data(), (count + 7) / 8, CInputStream::kRA_Advance);
  info.mMeshNumbers = rstl::vector< ushort >(in);
  info.mLods.resize(in.ReadUint8(), SRenderModelLOD());
  for (int i = 0; i < info.mLods.size(); ++i) {
    SRenderModelLOD& lod = info.mLods[i];
    read_mesh_range(in, info.mMeshNumbers, lod.mMeshes[0]);
    read_mesh_range(in, info.mMeshNumbers, lod.mMeshes[1]);
    read_mesh_range(in, info.mMeshNumbers, lod.mMeshes[2]);
    read_mesh_range(in, info.mMeshNumbers, lod.mMeshes[3]);
    read_mesh_range(in, info.mMeshNumbers, lod.mMeshes[4]);
  }
  const int rule = in.ReadInt32();
  if (rule != 0) {
    info.mLodRule.reset(NEW SRenderModelLODRule());
    info.mLodRule->mType = SRenderModelLODRule::EType(rule);
    if (rule == SRenderModelLODRule::kT_CameraDistance) {
      for (int i = 0; i < info.mLods.size(); ++i) {
        info.mLodRule->mDistances.push_back(in.ReadReal32());
      }
    }
  }
}

CGraphicsModelLoadContext::CGraphicsModelLoadContext() {}

CGraphicsModelLoadContext::~CGraphicsModelLoadContext() {}

bool CGraphicsModelLoadContext::FinishModel_AnyThread(CInputStream& in, const CObjectId& requester) {
  CFourCC::PeekFourCC(in);
  const CFormDescriptor form(in);
  const CChunkDescriptor headChunk(in);
  NModelFormat::SModelHeader header(in);
  const rstl::weak_ptr< IObjectStore > weakStore = CStoreManager::GetStoreById(mStoreId);
  const rstl::strong_ptr< IObjectStore > store = weakStore.lock();
  CMaterialCache materials;
  CGraphicsModelLoadUtil::LoadMaterialCache(materials, in, *store, requester, header.mBounds);
  const CChunkDescriptor meshChunk(in);
  SMeshLoadInformation meshes;
  read_meshes(meshes, in);
  CGraphicsModelLoadUtil::TVertexBuffers vertexBuffers;
  CGraphicsModelLoadUtil::LoadNormalVertexBuffers(in, mLoad, vertexBuffers);
  CGraphicsModelLoadUtil::TIndexBuffers indexBuffers;
  CGraphicsModelLoadUtil::LoadNormalIndexBuffers(in, mLoad, indexBuffers);
  mModel.reset(NEW CRenderModel());
  mModel->TakeOwnership(rstl::move(meshes), rstl::move(materials), rstl::move(vertexBuffers),
                        rstl::move(indexBuffers), rstl::move(header.mDataSources), rstl::move(header.mCustomData),
                        header.mBounds);
  return true;
}

CFactoryFnReturn CGraphicsModelLoadContext::BuildFactoryReturn() {
  return CFactoryFnReturn(rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CRenderModel >(mModel.release())));
}

CGraphicsSkinnedModelLoadContext::CGraphicsSkinnedModelLoadContext() {}

CGraphicsSkinnedModelLoadContext::~CGraphicsSkinnedModelLoadContext() {}

bool CGraphicsSkinnedModelLoadContext::FinishModel_AnyThread(CInputStream& in, const CObjectId& requester) {
  CFourCC::PeekFourCC(in);
  const CFormDescriptor form(in);
  const CChunkDescriptor skinnedChunk(in);
  NModelFormat::SSkinnedModelHeader skinned(in);
  const CChunkDescriptor headChunk(in);
  NModelFormat::SModelHeader header(in);
  const rstl::weak_ptr< IObjectStore > weakStore = CStoreManager::GetStoreById(mStoreId);
  const rstl::strong_ptr< IObjectStore > store = weakStore.lock();
  CMaterialCache materials;
  CGraphicsModelLoadUtil::LoadMaterialCache(materials, in, *store, requester, header.mBounds);
  const CChunkDescriptor meshChunk(in);
  SMeshLoadInformation meshes;
  read_meshes(meshes, in);
  CGraphicsModelLoadUtil::TVertexBuffers vertexBuffers;
  CGraphicsModelLoadUtil::LoadSkinnedVertexBuffers(in, mLoad, vertexBuffers);
  CGraphicsModelLoadUtil::TIndexBuffers indexBuffers;
  CGraphicsModelLoadUtil::LoadNormalIndexBuffers(in, mLoad, indexBuffers);
  mModel.reset(NEW CRenderSkinnedModel(rstl::move(skinned.mSwitchedMeshes), rstl::move(skinned.mMeshStates),
                                       skinned.mBoneCount));
  mModel->TakeOwnership(rstl::move(meshes), rstl::move(materials), rstl::move(vertexBuffers),
                        rstl::move(indexBuffers), rstl::move(header.mDataSources), rstl::move(header.mCustomData),
                        header.mBounds);
  return true;
}

CFactoryFnReturn CGraphicsSkinnedModelLoadContext::BuildFactoryReturn() {
  return CFactoryFnReturn(
      rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CRenderSkinnedModel >(mModel.release())));
}

CGraphicsWorldModelLoadContext::CGraphicsWorldModelLoadContext() {}

CGraphicsWorldModelLoadContext::~CGraphicsWorldModelLoadContext() {}

bool CGraphicsWorldModelLoadContext::FinishModel_AnyThread(CInputStream& in, const CObjectId& requester) {
  CFourCC::PeekFourCC(in);
  const CFormDescriptor form(in);
  const CChunkDescriptor worldChunk(in);
  const NModelFormat::SWorldModelHeader world(in);
  rstl::single_ptr< CRenderOctree > octree(NEW CRenderOctree(in));
  rstl::vector< CAABox > meshBounds(in);
  rstl::vector< float > meshSortBiases(in);
  const ushort sortGroupCount = in.ReadUint16();
  rstl::vector< ushort > meshSortGroups(in);
  const CChunkDescriptor headChunk(in);
  NModelFormat::SModelHeader header(in);
  const rstl::weak_ptr< IObjectStore > weakStore = CStoreManager::GetStoreById(mStoreId);
  const rstl::strong_ptr< IObjectStore > store = weakStore.lock();
  CMaterialCache materials;
  CGraphicsModelLoadUtil::LoadMaterialCache(materials, in, *store, requester, header.mBounds);
  const CChunkDescriptor meshChunk(in);
  SMeshLoadInformation meshes;
  read_meshes(meshes, in);
  CGraphicsModelLoadUtil::TVertexBuffers vertexBuffers;
  CGraphicsModelLoadUtil::LoadNormalVertexBuffers(in, mLoad, vertexBuffers);
  CGraphicsModelLoadUtil::TIndexBuffers indexBuffers;
  CGraphicsModelLoadUtil::LoadNormalIndexBuffers(in, mLoad, indexBuffers);
  mModel.reset(NEW CRenderWorldModel());
  mModel->TakeOwnership(rstl::move(octree), rstl::move(meshBounds), rstl::move(meshSortBiases), sortGroupCount,
                        rstl::move(meshSortGroups));
  static_cast< CRenderModel* >(mModel.get())
      ->TakeOwnership(rstl::move(meshes), rstl::move(materials), rstl::move(vertexBuffers), rstl::move(indexBuffers),
                      rstl::move(header.mDataSources), rstl::move(header.mCustomData), header.mBounds);
  return true;
}

CFactoryFnReturn CGraphicsWorldModelLoadContext::BuildFactoryReturn() {
  return CFactoryFnReturn(rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CRenderWorldModel >(mModel.release())));
}

typedef rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(35) > TLoaderAllocator;

rstl::ncrc_ptr< CGraphicsBaseModelLoadContext > CGraphicsModelResourceLoader::BuildModelLoadContext() {
  return rstl::allocate_ncrc_ptr< CGraphicsModelLoadContext >(TLoaderAllocator());
}

rstl::ncrc_ptr< CGraphicsBaseModelLoadContext > CGraphicsModelResourceLoader::BuildSkinnedModelLoadContext() {
  return rstl::allocate_ncrc_ptr< CGraphicsSkinnedModelLoadContext >(TLoaderAllocator());
}

rstl::ncrc_ptr< CGraphicsBaseModelLoadContext > CGraphicsModelResourceLoader::BuildWorldModelLoadContext() {
  return rstl::allocate_ncrc_ptr< CGraphicsWorldModelLoadContext >(TLoaderAllocator());
}

CGraphicsModelResourceLoader::CGraphicsModelResourceLoader(
    const rstl::ncrc_ptr< CGraphicsBaseModelLoadContext >& context)
: mContext(context) {}

CGraphicsModelResourceLoader::~CGraphicsModelResourceLoader() {}

static inline uchar* AllocBytes(uint size, uint alignment) {
  return static_cast< uchar* >(
      CMemory::Alloc(size, IAllocator::kHI_Aligned, IAllocator::kSC_Default, alignment, "NA", "uint8"));
}

static inline void init_buffers(rstl::vector< SGraphicsLoadBuffer >& buffers,
                                const rstl::vector< NModelFormat::SBufferInfo >& infos) {
  buffers.resize(infos.size(), SGraphicsLoadBuffer());
  for (int i = 0; i < infos.size(); ++i) {
    buffers[i].mData = nullptr;
    buffers[i].mSize = infos[i].mSize;
  }
}

CFactoryFnReturn CGraphicsModelResourceLoader::LoadObject(const CObjectTag& tag, IResourceReader& reader,
                                                          IObjectStore* store,
                                                          rstl::optional_object< float > seconds) {
  const CStopwatch watch;
  while (has_time_remaining(watch, seconds)) {
    switch (mContext->GetStatus()) {
    case CGraphicsLoadContext::kS_Start:
      mContext->mStoreId = store->GetStoreId();
      mContext->mLoad.mReadAlignment = reader.GetReadAlignment();
      mContext->mLoad.mTag = tag;
      mContext->SetStatus(CGraphicsLoadContext::kS_Read);
      break;
    case CGraphicsLoadContext::kS_Read:
      if (!mHeadRequest) {
        const CMemory::CScopedAllocatorPusher allocator(tag.GetAllocator(), tag.GetTypeRef(), tag.GetId(),
                                                        tag.GetRequester());
        const uchar* const metaData = reader.GetMetaData();
        CMemoryInStream in(metaData, reader.GetMetaDataSize());
        mContext->mLoad.mMetaData = NModelFormat::SMetaData(in);
        SGraphicsModelLoadData& load = mContext->mLoad;
        const uint headSize = load.mMetaData.mHeadSize;
        load.mHeadSize = headSize;
        load.mHead.reset(AllocBytes(headSize, mContext->mLoad.mReadAlignment));
        mHeadRequest = reader.AsyncSeekRead(load.mHead.get(), headSize, IFileBase::kSO_Set, 0);
        const rstl::vector< NModelFormat::SReadBufferInfo >& reads = mContext->mLoad.mMetaData.mReads;
        uint largest = 0;
        for (int i = 0; i < reads.size(); ++i) {
          largest = rstl::max_val(largest, reads[i].mSize);
        }
        mCompressed.reset(AllocBytes(largest, mContext->mLoad.mReadAlignment));
        mRequest = reader.AsyncSeekRead(mCompressed.get(), reads[0].mSize, IFileBase::kSO_Set, reads[0].mOffset);
        init_buffers(load.mVertexBuffers, load.mMetaData.mVertexBuffers);
        init_buffers(load.mIndexBuffers, load.mMetaData.mIndexBuffers);
      }
      mContext->SetStatus(CGraphicsLoadContext::kS_Unknown2);
      break;
    case CGraphicsLoadContext::kS_Unknown2:
      mContext->AllocateResources_AnyThread();
      mContext->SetStatus(CGraphicsLoadContext::kS_Unknown3);
      break;
    case CGraphicsLoadContext::kS_Unknown3:
      mContext->SetStatus(CGraphicsLoadContext::kS_Reading);
      break;
    case CGraphicsLoadContext::kS_Reading: {
      if (!AreReadsComplete()) {
        return CFactoryFnReturn();
      }
      mRequest = rstl::ncrc_ptr< CFileSystemRequest >();
      if (mCompressed.get() == nullptr) {
        break;
      }
      SGraphicsModelLoadData& load = mContext->mLoad;
      load.mDecompressions.clear();
      load.mDecompressions.reserve(load.mVertexBuffers.size() + load.mIndexBuffers.size());
      for (int i = 0; i < load.mVertexBuffers.size(); ++i) {
        const NModelFormat::SBufferInfo& info = load.mMetaData.mVertexBuffers[i];
        if (info.mRead == load.mCurrentRead) {
          NDecompressionManager::SRequest request = {};
          request.mSource = mCompressed.get() + info.mOffset;
          request.mSourceLen = info.mCompressedSize;
          request.mDest = load.mVertexBuffers[i].mData;
          request.mDestLen = load.mVertexBuffers[i].mSize;
          AddDecompressionRequestOrProcess(load, request);
        }
      }
      for (int i = 0; i < load.mIndexBuffers.size(); ++i) {
        const NModelFormat::SBufferInfo& info = load.mMetaData.mIndexBuffers[i];
        if (info.mRead == load.mCurrentRead) {
          NDecompressionManager::SRequest request = {};
          request.mSource = mCompressed.get() + info.mOffset;
          request.mSourceLen = info.mCompressedSize;
          request.mDest = load.mIndexBuffers[i].mData;
          request.mDestLen = load.mIndexBuffers[i].mSize;
          AddDecompressionRequestOrProcess(load, request);
        }
      }
      const bool waiting = !load.mDecompressions.empty();
      mContext->SetStatus(CGraphicsLoadContext::kS_Unknown5);
      if (waiting) {
        return CFactoryFnReturn();
      }
      break;
    }
    case CGraphicsLoadContext::kS_Unknown5: {
      SGraphicsModelLoadData& load = mContext->mLoad;
      if (!load.mDecompressions.empty()) {
        if (!NDecompressionManager::is_decompression_complete(load.mDecompressions.data(),
                                                              load.mDecompressions.size())) {
          NDecompressionManager::sync_decompress_assist();
          return CFactoryFnReturn();
        }
        NDecompressionManager::free_async_decompress_handles(load.mDecompressions.data(),
                                                             load.mDecompressions.size());
        load.mDecompressions.clear();
      }
      if (++load.mCurrentRead < uint(load.mMetaData.mReads.size())) {
        const NModelFormat::SReadBufferInfo& read = load.mMetaData.mReads[load.mCurrentRead];
        mRequest = reader.AsyncSeekRead(mCompressed.get(), read.mSize, IFileBase::kSO_Set, read.mOffset);
        mContext->SetStatus(CGraphicsLoadContext::kS_Reading);
        break;
      }
      mCompressed.reset();
      if (mContext->FinishResource_AnyThread()) {
        mHeadRequest = rstl::ncrc_ptr< CFileSystemRequest >();
        mContext->SetStatus(CGraphicsLoadContext::kS_Finished);
      } else {
        mContext->SetStatus(CGraphicsLoadContext::kS_Failed);
      }
      break;
    }
    case CGraphicsLoadContext::kS_Finished:
      return mContext->BuildFactoryReturn();
    default:
      return CFactoryFnReturn();
    }
  }
  return CFactoryFnReturn();
}

bool CGraphicsModelResourceLoader::AreReadsComplete() const {
  return (!mHeadRequest || mHeadRequest->IsComplete()) && (!mRequest || mRequest->IsComplete());
}

[[gnu::weak]] void
CGraphicsModelResourceLoader::AddDecompressionRequestOrProcess(SGraphicsModelLoadData& load,
                                                               NDecompressionManager::SRequest& request) {
  if (NDecompressionManager::is_async_decompression_is_enabled()) {
    load.mDecompressions.push_back(NDecompressionManager::async_decompress(request));
  } else {
    CBufferedCompression::DecompressBuffer(request.mSource, request.mSourceLen, request.mDest, request.mDestLen);
  }
}

bool CGraphicsModelResourceLoader::UnloadObject(IObj* object, rstl::optional_object< float >) {
  if (object == nullptr) {
    return true;
  }
  while (mContext->GetStatus() == CGraphicsLoadContext::kS_Unknown5) {
    SGraphicsModelLoadData& load = mContext->mLoad;
    if (!load.mDecompressions.empty()) {
      if (!NDecompressionManager::is_decompression_complete(load.mDecompressions.data(),
                                                            load.mDecompressions.size())) {
        NDecompressionManager::sync_decompress_assist();
        return false;
      }
      NDecompressionManager::free_async_decompress_handles(load.mDecompressions.data(), load.mDecompressions.size());
      load.mDecompressions.clear();
    }
    mContext->SetStatus(CGraphicsLoadContext::kS_Finished);
  }
  switch (mContext->GetStatus()) {
  case CGraphicsLoadContext::kS_Start:
  case CGraphicsLoadContext::kS_Read:
  case CGraphicsLoadContext::kS_Unknown3:
  case CGraphicsLoadContext::kS_Reading:
  case CGraphicsLoadContext::kS_Unknown6:
  case CGraphicsLoadContext::kS_Finished:
  case CGraphicsLoadContext::kS_Failed:
    NGameFile::cancel_read_request(mHeadRequest);
    NGameFile::cancel_read_request(mRequest);
    mContext->DestroyObject_AnyThread(object);
    mContext = rstl::ncrc_ptr< CGraphicsBaseModelLoadContext >();
    return true;
  case CGraphicsLoadContext::kS_Processing:
    return false;
  default:
    return true;
  }
}

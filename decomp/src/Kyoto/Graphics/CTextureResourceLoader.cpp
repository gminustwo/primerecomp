#include "Kyoto/Graphics/CTextureResourceLoader.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/FileSystem/NGameFile.hpp"
#include "Kyoto/IResourceReader.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

CTextureResourceLoader::CTextureResourceLoader()
: mContext(BuildLoadContext()), mDecompressing(false), mNextBuffer(0) {}

CTextureResourceLoader::~CTextureResourceLoader() {
  for (SRead& read : mReads) {
    read.mRequest = rstl::ncrc_ptr< CFileSystemRequest >();
  }
}

CFactoryFnReturn CTextureResourceLoader::LoadObject(const CObjectTag& tag, IResourceReader& reader, IObjectStore*,
                                                    rstl::optional_object< float > seconds) {
  const CStopwatch watch;
  rstl::optional_object< float > left = seconds;
  bool wait = false;
  while (!wait && has_time_remaining(watch, seconds)) {
    wait = true;
    switch (mContext->GetStatus()) {
    case CGraphicsLoadContext::kS_Start:
      mContext->mLoad.mTag = tag;
      mContext->mLoad.mReadAlignment = reader.GetReadAlignment();
      mContext->SetStatus(CGraphicsLoadContext::kS_Read);
      wait = false;
      break;
    case CGraphicsLoadContext::kS_Read:
      if (mReads.size() == 0) {
        const CMemory::CScopedAllocatorPusher allocator(tag.GetAllocator(), tag.GetTypeRef(), tag.GetId(),
                                                        tag.GetRequester());
        const uchar* const metaData = reader.GetMetaData();
        CMemoryInStream in(metaData, reader.GetMetaDataSize());
        NTextureFormat::SMetaData::PeekVersion(in);
        mContext->mLoad.mMetaData = NTextureFormat::SMetaData(in);
        SGraphicsTextureLoadData& load = mContext->mLoad;
        const NTextureFormat::SMetaData& info = load.mMetaData;
        const bool typed = (info.x8_ & 1) != 0;
        mReads.resize(info.mReads.size());
        for (int i = 0; i < info.mReads.size(); ++i) {
          const NTextureFormat::SReadInfo& part = info.mReads[i];
          SRead& read = mReads[i];
          const IFileBase::EPriority priority =
              typed && int(part.mType) != 0 ? IFileBase::EPriority(2) : reader.GetDefaultPriority();
          read.mType = typed ? part.mType : NTextureFormat::EReadType(0);
          read.mData.reset(static_cast< uchar* >(CMemory::Alloc(
              part.mSize, IAllocator::kHI_Aligned, IAllocator::kSC_Default, load.mReadAlignment, "NA", "uint8")));
          read.mRequest = reader.AsyncSeekReadPrio(read.mData.get(), part.mSize, IFileBase::kSO_Set, part.mOffset,
                                                   priority);
        }
        load.mHeadSize = info.mHeadSize;
        load.mHead = mReads[0].mData.get();
        load.mBuffers.resize(1, SGraphicsLoadBuffer());
        load.mBuffers[0].mData = nullptr;
        load.mBuffers[0].mSize = info.mGpuSize;
      }
      mContext->SetStatus(CGraphicsLoadContext::kS_Unknown2);
      wait = false;
      break;
    case CGraphicsLoadContext::kS_Unknown2:
      mContext->AllocateResources_AnyThread();
      mContext->SetStatus(CGraphicsLoadContext::kS_Unknown3);
      wait = false;
      break;
    case CGraphicsLoadContext::kS_Unknown3:
      mContext->SetStatus(CGraphicsLoadContext::kS_Reading);
      wait = false;
      break;
    case CGraphicsLoadContext::kS_Reading: {
      if (!AreRequiredReadsComplete()) {
        break;
      }
      for (SRead& read : mReads) {
        if (int(read.mType) == 0) {
          read.mRequest = rstl::ncrc_ptr< CFileSystemRequest >();
        }
      }
      SGraphicsTextureLoadData& load = mContext->mLoad;
      load.mDecompressions.clear();
      load.mDecompressions.reserve(load.mMetaData.mBuffers.size());
      const int count = load.mMetaData.mBuffers.size();
      bool stopped = false;
      for (int i = mNextBuffer; i < count; ++i) {
        const NTextureFormat::SCompressedBufferInfo& info = load.mMetaData.mBuffers[i];
        SRead& read = mReads[info.mIndex];
        if (read.mData.get() != nullptr && int(read.mType) == 0) {
          if (mDecompressing) {
            CBufferedCompression::DecompressBuffer(mDecompression, left);
          } else {
            NDecompressionManager::SRequest request = {};
            request.mSource = read.mData.get() + info.mOffset;
            request.mSourceLen = info.mSize;
            request.mDest = load.mBuffers[0].mData + info.mDestOffset;
            request.mDestLen = info.mDestSize;
            AddDecompressionRequestOrProcess(load, request, left);
          }
          if (!mDecompression.IsDone()) {
            mNextBuffer = i;
            stopped = true;
            break;
          }
          mDecompressing = false;
        }
        if (i == load.mMetaData.mBuffers.size() - 1) {
          mNextBuffer = 0;
        }
        if (seconds.valid()) {
          left = *seconds - watch.GetElapsedTime();
        }
      }
      if (mDecompressing) {
        break;
      }
      wait = stopped || load.mDecompressions.size() != 0;
      mContext->SetStatus(CGraphicsLoadContext::kS_Unknown5);
      break;
    }
    case CGraphicsLoadContext::kS_Unknown5: {
      SGraphicsTextureLoadData& load = mContext->mLoad;
      if (!load.mDecompressions.empty()) {
        if (!NDecompressionManager::is_decompression_complete(load.mDecompressions.data(),
                                                              load.mDecompressions.size())) {
          NDecompressionManager::sync_decompress_assist();
          break;
        }
        NDecompressionManager::free_async_decompress_handles(load.mDecompressions.data(),
                                                             load.mDecompressions.size());
        load.mDecompressions.clear();
      }
      for (const NTextureFormat::SCompressedBufferInfo& info : load.mMetaData.mBuffers) {
        SRead& read = mReads[info.mIndex];
        if (int(read.mType) == 1) {
          mContext->mStreamingRequest = rstl::move(read.mRequest);
          mContext->mStreamingData = rstl::move(read.mData);
          mContext->mStreamingBuffer = info;
        }
      }
      mContext->SetStatus(mContext->FinishTexture_AnyThread() ? CGraphicsLoadContext::kS_Unknown6
                                                              : CGraphicsLoadContext::kS_Failed);
      wait = false;
      break;
    }
    case CGraphicsLoadContext::kS_Unknown6:
      if (mContext->RequiresFinishResource_GraphicsThread()) {
        if (CGraphicsLoadProxy::IsLoadQueueFull()) {
          break;
        }
        mContext->SetStatus(CGraphicsLoadContext::kS_Processing);
        CGraphicsLoadProxy::AddCommandToLoadQueue(
            rstl::single_ptr< IGraphicsLoadQueueCommand >(NEW CGraphicsLoadQueueCommand_FinishResource(mContext)));
      } else {
        mContext->SetStatus(CGraphicsLoadContext::kS_Finished);
      }
      wait = false;
      break;
    case CGraphicsLoadContext::kS_Finished:
      mContext->Cleanup();
      return CFactoryFnReturn(rstl::auto_ptr< IObj >(
          NEW TObjOwnerDerivedFromIObj< CGraphicsTextureToken >(mContext->mToken.release())));
    default:
      break;
    }
    if (seconds.valid()) {
      left = *seconds - watch.GetElapsedTime();
    }
  }
  return CFactoryFnReturn();
}

bool CTextureResourceLoader::AreRequiredReadsComplete() const {
  for (const SRead& read : mReads) {
    if (int(read.mType) == 0 && read.mRequest && !read.mRequest->IsComplete()) {
      return false;
    }
  }
  return true;
}

void CTextureResourceLoader::ProcessExistingDecompressionRequest(rstl::optional_object< float > seconds) {
  CBufferedCompression::DecompressBuffer(mDecompression, seconds);
}

void CTextureResourceLoader::AddDecompressionRequestOrProcess(SGraphicsTextureLoadData& load,
                                                              NDecompressionManager::SRequest& request,
                                                              rstl::optional_object< float > seconds) {
  if (NDecompressionManager::is_async_decompression_is_enabled()) {
    load.mDecompressions.push_back(NDecompressionManager::async_decompress(request));
  } else {
    mDecompression = CBufferedCompression::SDecompressionState(request.mSource, request.mSourceLen, request.mDest,
                                                               request.mDestLen);
    mDecompressing = true;
    CBufferedCompression::DecompressBuffer(mDecompression, seconds);
  }
}

bool CTextureResourceLoader::UnloadObject(IObj* object, rstl::optional_object< float > seconds) {
  if (object == nullptr && (!mContext || mContext->mToken.get() == nullptr)) {
    return true;
  }
  const CStopwatch watch;
  while (has_time_remaining(watch, seconds)) {
    switch (mContext->GetStatus()) {
    case CGraphicsLoadContext::kS_Unknown5: {
      SGraphicsTextureLoadData& load = mContext->mLoad;
      if (!load.mDecompressions.empty()) {
        if (!NDecompressionManager::is_decompression_complete(load.mDecompressions.data(),
                                                              load.mDecompressions.size())) {
          NDecompressionManager::sync_decompress_assist();
          return false;
        }
        NDecompressionManager::free_async_decompress_handles(load.mDecompressions.data(),
                                                             load.mDecompressions.size());
        load.mDecompressions.clear();
      }
      mContext->SetStatus(CGraphicsLoadContext::kS_Finished);
      break;
    }
    case CGraphicsLoadContext::kS_Start:
    case CGraphicsLoadContext::kS_Read:
    case CGraphicsLoadContext::kS_Unknown3:
    case CGraphicsLoadContext::kS_Reading:
    case CGraphicsLoadContext::kS_Unknown6:
    case CGraphicsLoadContext::kS_Finished:
    case CGraphicsLoadContext::kS_Failed:
      for (SRead& read : mReads) {
        NGameFile::cancel_read_request(read.mRequest);
      }
      if (!CGraphicsLoadProxy::IsLoadQueueFull()) {
        mContext->SetStatus(CGraphicsLoadContext::kS_Releasing);
        CGraphicsLoadProxy::AddCommandToLoadQueue(rstl::single_ptr< IGraphicsLoadQueueCommand >(
            NEW CGraphicsLoadQueueCommand_ReleaseResource(mContext, object)));
      }
      return false;
    case CGraphicsLoadContext::kS_Processing:
    case CGraphicsLoadContext::kS_Releasing:
      return false;
    case CGraphicsLoadContext::kS_Released:
      mContext->DestroyObject_AnyThread(object);
      mContext = rstl::ncrc_ptr< CGraphicsTextureLoadContext >();
      return true;
    default:
      return true;
    }
  }
  return true;
}

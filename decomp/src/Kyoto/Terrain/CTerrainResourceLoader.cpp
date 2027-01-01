#include "Kyoto/Terrain/CTerrainResourceLoader.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/FileSystem/NGameFile.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/IResourceReader.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "Kyoto/Terrain/CTerrainRuntimeDescription.hpp"

SGraphicsTerrainLoadData::SGraphicsTerrainLoadData() : mReadAlignment(1), mSize(0) {}

CTerrainResourceLoader::CTerrainResourceLoader() : mContext(rstl::make_ncrc_ptr< CTerrainLoadContext >()) {}

CTerrainResourceLoader::~CTerrainResourceLoader() { mRequest = rstl::ncrc_ptr< CFileSystemRequest >(); }

CFactoryFnReturn CTerrainResourceLoader::LoadObject(const CObjectTag& tag, IResourceReader& reader, IObjectStore* store,
                                                    rstl::optional_object< float > seconds) {
  const CStopwatch watch;
  while (has_time_remaining(watch, seconds)) {
    switch (mContext->GetStatus()) {
    case CGraphicsLoadContext::kS_Start:
      mContext->mStoreId = store->GetStoreId();
      mContext->mLoad.mTag = tag;
      mContext->mLoad.mReadAlignment = reader.GetReadAlignment();
      mContext->SetStatus(CGraphicsLoadContext::kS_Read);
      break;
    case CGraphicsLoadContext::kS_Read:
      if (!mRequest) {
        const uchar* const metaData = reader.GetMetaData();
        CMemoryInStream in(metaData, reader.GetMetaDataSize());
        mContext->mLoad.mMetaData = NTerrainFormat::SMetaData(in);
        SGraphicsTerrainLoadData& load = mContext->mLoad;
        load.mSize = load.mMetaData.x4_;
        load.mData.reset(static_cast< uchar* >(CMemory::Alloc(uint(load.mMetaData.x4_), IAllocator::kHI_Aligned,
                                                              IAllocator::kSC_Default, load.mReadAlignment, "NA",
                                                              "uint8")));
        mRequest = reader.AsyncSeekRead(load.mData.get(), load.mSize, IFileBase::kSO_Set, 0);
        mContext->mBuffer.mOffset = load.mMetaData.mBuffer.mSize;
        mContext->mBuffer.mSize = load.mMetaData.mBuffer.mOffset;
      }
      mContext->SetStatus(CGraphicsLoadContext::kS_Unknown3);
      break;
    case CGraphicsLoadContext::kS_Unknown3:
      mContext->SetStatus(CGraphicsLoadContext::kS_Reading);
      break;
    case CGraphicsLoadContext::kS_Reading:
      if (AreReadsComplete() && !CGraphicsLoadProxy::IsLoadQueueFull()) {
        mRequest = rstl::ncrc_ptr< CFileSystemRequest >();
        mContext->SetStatus(CGraphicsLoadContext::kS_Processing);
        CGraphicsLoadProxy::AddCommandToLoadQueue(
            rstl::single_ptr< IGraphicsLoadQueueCommand >(NEW CGraphicsLoadQueueCommand_FinishResource(mContext)));
      }
      break;
    case CGraphicsLoadContext::kS_Finished: {
      CTerrainRuntimeDescription* const terrain = mContext->mTerrain.release();
      return CFactoryFnReturn(
          rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CTerrainRuntimeDescription >(terrain)));
    }
    default:
      break;
    }
  }
  return CFactoryFnReturn();
}

bool CTerrainResourceLoader::AreReadsComplete() const { return !mRequest || mRequest->IsComplete(); }

bool CTerrainResourceLoader::UnloadObject(IObj* object, rstl::optional_object< float >) {
  if (object == nullptr && (!mContext || !mContext->mTerrain)) {
    return true;
  }
  switch (mContext->GetStatus()) {
  case CGraphicsLoadContext::kS_Start:
  case CGraphicsLoadContext::kS_Read:
  case CGraphicsLoadContext::kS_Unknown3:
  case CGraphicsLoadContext::kS_Reading:
  case CGraphicsLoadContext::kS_Finished:
  case CGraphicsLoadContext::kS_Failed: {
    NGameFile::cancel_read_request(mRequest);
    if (CGraphicsLoadProxy::IsLoadQueueFull()) {
      return false;
    }
    rstl::single_ptr< IGraphicsLoadQueueCommand > command(
        NEW CGraphicsLoadQueueCommand_ReleaseResource(mContext, object));
    mContext.reset();
    CGraphicsLoadProxy::AddCommandToLoadQueue(rstl::move(command));
    return true;
  }
  case CGraphicsLoadContext::kS_Unknown2:
  case CGraphicsLoadContext::kS_Processing:
    return false;
  default:
    return true;
  }
}

uint CTerrainLoadContext::GetAllocCategory() const { return 0x21; }

CTerrainLoadContext::CTerrainLoadContext() : mBuffer(0, 0), mStoreId(0) {}

CTerrainLoadContext::~CTerrainLoadContext() {}

bool CTerrainLoadContext::FinishTerrain(CInputStream& in) {
  if (CFourCC::PeekFourCC(in) != CFourCC('R', 'F', 'R', 'M')) {
    return false;
  }
  const CFormDescriptor form(in);
  if (form.GetType() != CFourCC('T', 'E', 'R', 'R') || form.GetVersion() != NTerrainFormat::QueryTerrainReaderVersion()) {
    return false;
  }
  const CChunkDescriptor chunk(in);
  return chunk.GetType() == CFourCC('C', 'H', 'A', 'N') && BuildTerrainResource(in);
}

CGraphicsLoadContext::EResult
CTerrainLoadContext::FinishResource_GraphicsThread(const rstl::optional_object< float >&) {
  CMemoryInStream in(mLoad.mData.get(), mLoad.mSize);
  return FinishTerrain(in) ? kR_Done : kR_Failed;
}

void CTerrainLoadContext::Cleanup() {}

CGraphicsLoadContext::EResult
CTerrainLoadContext::DestroyObject_GraphicsThread(IObj* object, const rstl::optional_object< float >&) {
  mTerrain.reset();
  delete object;
  return kR_Done;
}

CGraphicsLoadContext::EResult CTerrainLoadContext::DestroyObject_AnyThread(IObj*) { return kR_Done; }

bool CTerrainLoadContext::BuildTerrainResource(CInputStream& in) {
  mTerrain.reset(NEW CTerrainRuntimeDescription(in, mBuffer.mSize, mBuffer.mOffset, mLoad.mTag, mStoreId));
  return true;
}

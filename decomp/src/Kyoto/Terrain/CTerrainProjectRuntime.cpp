#include "Kyoto/Terrain/CTerrainProjectRuntime.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "rstl/algorithm.hpp"

static const int kMaxLoadRequests = 256;

STerrainLoadRequest::STerrainLoadRequest(int level, const CVector2i& bufferTile, const CVector2i& tile)
: mLevel(level), mBufferTile(bufferTile), mTile(tile), mHasData(false) {}

STerrainLoadRequest::STerrainLoadRequest() : mLevel(0), mBufferTile(0, 0), mTile(0, 0), mHasData(false) {}

CTerrainLODLoadRequests::CTerrainLODLoadRequests() : mLevel(0) {}

void CTerrainLODLoadRequests::Initialize(int maxRequests) { mRequests.reserve(maxRequests); }

void CTerrainLODLoadRequests::QueueLoadRequest(const STerrainLoadRequest& request) {
  mLevel = request.mLevel;
  mRequests.push_back(request);
}

void CTerrainLODLoadRequests::ClearLoadRequests() { mRequests.clear(); }

bool CTerrainLODLoadRequests::HasLoadRequests() const { return !mRequests.empty(); }

bool CTerrainLODLoadRequests::LoadRequestsComplete() const {
  for (const STerrainLoadRequest& request : mRequests) {
    if (!request.mRequest->IsComplete()) {
      return false;
    }
  }
  return true;
}

rstl::vector< STerrainLoadRequest >& CTerrainLODLoadRequests::LoadRequests() { return mRequests; }

CTerrainProjectRuntime::CTerrainProjectRuntime(IObjectStore& store, const CObjectTag& tag)
: mDescription(store.GetObj(tag)), mTag(tag) {
  const int levelCount = GetMetaData().GetQuadTreeDepth();
  mRequests.Initialize(kMaxLoadRequests);
  mLODStreams.reserve(levelCount);
  uint bufferSize = 0;
  for (int i = 0; i < levelCount; ++i) {
    const STerrainLODStream& stream = mDescription->GetLODStream(i);
    bufferSize = rstl::max_val(bufferSize, stream.mTileSize * kMaxLoadRequests);
    mLODStreams.push_back(stream);
  }
  mStream.InitBuffer(bufferSize);
}

const CTerrainProjectMetaData& CTerrainProjectRuntime::GetMetaData() const { return mDescription->GetMetaData(); }

void CTerrainProjectRuntime::CLODDataStream::InitBuffer(int size) {
  mData.reset(static_cast< uchar* >(
      CMemory::Alloc(size, IAllocator::kHI_Aligned, IAllocator::kSC_Default, 8, "NA", "uint8")));
}

CTerrainProjectRuntime::~CTerrainProjectRuntime() {}

void CTerrainProjectRuntime::QueueLoadRequest(const STerrainLoadRequest& request) {
  if (!mRequests.HasLoadRequests()) {
    mStream.Reset();
  }
  mRequests.QueueLoadRequest(request);
}

void CTerrainProjectRuntime::CLODDataStream::Reset() { mPosition = 0; }

void CTerrainProjectRuntime::SubmitLoadRequests(int level) {
  const uint dataOffset = mDescription->GetDataOffset();
  if (!mRequests.HasLoadRequests()) {
    return;
  }
  const CTerrainProjectMetaData& metaData = GetMetaData();
  const STerrainLODStream& stream = mLODStreams[level];
  const uint tileSize = stream.mTileSize;
  uchar* data = mStream.WritePtr(0);
  for (STerrainLoadRequest& request : mRequests.LoadRequests()) {
    const int tileOffset = metaData.GetTileDataOffset(request.mLevel, request.mTile, tileSize);
    if (tileOffset >= 0) {
      const uint offset = tileOffset + dataOffset + stream.mOffset;
      const rstl::strong_ptr< IObjectStore > store = mDescription->GetLockedStore();
      request.mRequest = store->GetFactory()->LoadResourcePartAsyncPrio(mTag, offset, tileSize, data,
                                                                        IFileBase::EPriority(1));
      request.mHasData = true;
    }
    if (!request.mRequest) {
      CBasics::FastMemSet(data, 0, tileSize);
      request.mRequest = rstl::ncrc_ptr< CFileSystemRequest >(NEW CDummyFileSystemRequest());
      request.mHasData = false;
    }
    data = mStream.WritePtr(tileSize);
  }
}

uchar* CTerrainProjectRuntime::CLODDataStream::WritePtr(int size) {
  mPosition += size;
  return mData.get() + mPosition;
}

bool CTerrainProjectRuntime::LoadRequestsComplete(int, bool wait) {
  if (!mRequests.LoadRequestsComplete()) {
    if (!wait) {
      return false;
    }
    while (!mRequests.LoadRequestsComplete()) {
    }
  }
  mStream.Reset();
  return true;
}

const NTerrainFormat::STerrainChannelDescription&
CTerrainProjectRuntime::GetChannelDescription(NTerrainFormat::ETerrainChannelID id) const {
  return mDescription->GetChannelDescription(id);
}

const STerrainLODStream& CTerrainProjectRuntime::GetLODStream(uint level) const { return mLODStreams[level]; }

CTerrainLODLoadRequests& CTerrainProjectRuntime::LoadRequests() { return mRequests; }

const uchar* CTerrainProjectRuntime::GetReadPtr(int size) { return mStream.GetReadPtr(size); }

const uchar* CTerrainProjectRuntime::CLODDataStream::GetReadPtr(int size) {
  mPosition += size;
  return mData.get() + mPosition;
}

CTerrainProjectRuntime::CLODDataStream::CLODDataStream() : mPosition(0) {}

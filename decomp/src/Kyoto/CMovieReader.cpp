#include "Kyoto/CMovieReader.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CStoreManager.hpp"
#include "Kyoto/FileSystem/CGameFile.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Threads/CThread.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"

namespace {

// Reads a file that isn't in a pak. The names are guesses.
class CMovieFileReader : public IResourceReader {
public:
  explicit CMovieFileReader(const rstl::string& name)
  : mFile(name), mPriority(IFileBase::EPriority(1)), mSize(mFile.GetFileSize()), mReadAlignment(mFile.GetReadAlignment()) {}
  ~CMovieFileReader() override {}
  rstl::ncrc_ptr< CFileSystemRequest > AsyncSeekReadPrio(void* dest, size_t len, IFileBase::ESeekOrigin origin,
                                                         long offset, IFileBase::EPriority priority) override {
    return mFile.AsyncRead(dest, len, origin, offset, priority);
  }
  rstl::ncrc_ptr< CFileSystemRequest > AsyncSeekRead(void* dest, size_t len, IFileBase::ESeekOrigin origin,
                                                     long offset) override {
    return mFile.AsyncRead(dest, len, origin, offset, mPriority);
  }
  rstl::ncrc_ptr< CFileSystemRequest > AsyncRead(void* dest, size_t len) override {
    return mFile.AsyncRead(dest, len, IFileBase::ESeekOrigin(0), 0, mPriority);
  }
  size_t SyncSeekRead(void* dest, size_t len, IFileBase::ESeekOrigin origin, long offset) override {
    return mFile.SeekRead(dest, len, origin, offset);
  }
  size_t GetResourceOffset() const override { return mFile.GetFilePosition(); }
  size_t GetResourceUncompressedSize() const override { return mSize; }
  size_t GetResourceCompressedSize() const override { return mSize; }
  const uchar* GetMetaData() const override { return nullptr; }
  size_t GetMetaDataSize() const override { return 0; }
  size_t GetReadAlignment() const override { return mReadAlignment; }
  IFileBase::EPriority GetDefaultPriority() const override { return mPriority; }

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(35), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  CGameFile mFile;
  IFileBase::EPriority mPriority;
  size_t mSize;
  size_t mReadAlignment;
};
CHECK_SIZEOF(CMovieFileReader, 0x50);

} // namespace

static inline IResourceReader* find_reader(const CObjectId& id, int storeId) {
  if (id != gkInvalidAssetId && storeId != 0) {
    const rstl::strong_ptr< IObjectStore > store = CStoreManager::GetStoreById(storeId).lock();
    if (store.get() != nullptr) {
      const uint type = store->GetFactory()->GetTypeById(id);
      return store->GetFactory()->FindResourceReader(CObjectTag(type, id, gkInvalidAssetId, nullptr));
    }
  }
  return nullptr;
}

CMovieReader::CReaderPtr::CReaderPtr(const CObjectId& id, int storeId)
: rstl::single_ptr< IResourceReader >(find_reader(id, storeId)) {}

CMovieReader::CMovieReader(const CObjectId& id, int storeId) : mReader(id, storeId), mOffset(CFormDescriptor::skFormDescSize) {}

CMovieReader::CMovieReader(const rstl::string& name) : mReader(new CMovieFileReader(name)), mOffset(0) {}

ulong CMovieReader::GetFileSize() const { return mReader->GetResourceUncompressedSize(); }

ulong CMovieReader::Read(void* to, ulong size, ulong offset) {
  return mReader->SyncSeekRead(to, size, IFileBase::ESeekOrigin(0), long(mOffset + offset));
}

void CMovieReaderAsync::RefillAllChunks(ulong offset) {
  for (int i = 0; i < mChunkCount; ++i) {
    mRequests[i] = rstl::ncrc_ptr< CFileSystemRequest >();
  }
  mAvailable = 0;
  mRequested = 0;
  mFirstChunk = 0;
  mFirstOffset = offset;
  mReadChunk = 0;
  mReadOffset = 0;
  for (int i = 0; i < mChunkCount; ++i) {
    RequestFillUnusedChunk(i, mFirstOffset + mChunkSize * ulong(long(i)));
  }
}

void CMovieReaderAsync::RequestFillUnusedChunk(int chunk, ulong offset) {
  if (offset < GetFileSize()) {
    mRequests[chunk] = mReader.GetReader()->AsyncSeekReadPrio(mBuffer.get() + mChunkSize * ulong(long(chunk)), mChunkSize,
                                                              IFileBase::ESeekOrigin(0), long(mReader.GetOffset() + offset),
                                                              IFileBase::EPriority(0));
  } else {
    mRequests[chunk] = rstl::make_ncrc_ptr< CDummyFileSystemRequest >();
  }
  ++mRequested;
}

void CMovieReaderAsync::RefillOldChunks() {
  while (GetCurrentReadChunkDelta() > mOldChunks) {
    const int chunk = mFirstChunk;
    mFirstChunk = (chunk + 1) % mChunkCount;
    mFirstOffset += mChunkSize;
    --mAvailable;
    RequestFillUnusedChunk(chunk, mFirstOffset + mChunkSize * ulong(long(mChunkCount) - 1));
  }
}

int CMovieReaderAsync::GetCurrentReadChunkDelta() const {
  return (mReadChunk < mFirstChunk ? mChunkCount + mReadChunk : mReadChunk) - mFirstChunk;
}

CMovieReaderAsync::CMovieReaderAsync(const CObjectId& id, int storeId, int chunkCount, ulong chunkSize, int oldChunks,
                                     IAllocator::EHint hint)
: mReader(id, storeId)
, mChunkCount(chunkCount)
, mChunkSize(chunkSize)
, mOldChunks(oldChunks)
, mAvailable(0)
, mRequested(0)
, mFirstChunk(0)
, mFirstOffset(0)
, mReadChunk(0)
, mReadOffset(0)
, mBuffer(static_cast< uchar* >(CMemory::Alloc(ulong(long(chunkCount)) * chunkSize, IAllocator::EHint(hint | 2),
                                               IAllocator::EScope(1), mReader.GetReader()->GetReadAlignment(), "NA", "uint8")))
, mRequests(chunkCount) {
  for (int i = 0; i < mChunkCount; ++i) {
    RequestFillUnusedChunk(i, mChunkSize * ulong(long(i)));
  }
}

CMovieReaderAsync::CMovieReaderAsync(const rstl::string& name, int chunkCount, ulong chunkSize, int oldChunks,
                                     IAllocator::EHint hint)
: mReader(name)
, mChunkCount(chunkCount)
, mChunkSize(chunkSize)
, mOldChunks(oldChunks)
, mAvailable(0)
, mRequested(0)
, mFirstChunk(0)
, mFirstOffset(0)
, mReadChunk(0)
, mReadOffset(0)
, mBuffer(static_cast< uchar* >(CMemory::Alloc(ulong(long(chunkCount)) * chunkSize, IAllocator::EHint(hint | 2),
                                               IAllocator::EScope(1), mReader.GetReader()->GetReadAlignment(), "NA", "uint8")))
, mRequests(chunkCount) {
  for (int i = 0; i < mChunkCount; ++i) {
    RequestFillUnusedChunk(i, mChunkSize * ulong(long(i)));
  }
}

ulong CMovieReaderAsync::GetFileSize() const { return mReader.GetFileSize(); }

CMovieReaderAsync::ESeek CMovieReaderAsync::SeekAvailable(ulong offset) {
  const ulong available = mFirstOffset + mChunkSize * ulong(long(mAvailable));
  if (offset >= mFirstOffset && offset < available) {
    const ulong ahead = offset - mFirstOffset;
    const ulong chunks = ahead / mChunkSize;
    mReadOffset = ahead - chunks * mChunkSize;
    mReadChunk = int((chunks + ulong(long(mFirstChunk))) % ulong(long(mChunkCount)));
    RefillOldChunks();
    return kS_Available;
  }
  const ulong requested = mFirstOffset + mChunkSize * ulong(long(mRequested) + long(mAvailable));
  return offset >= available && offset < requested ? kS_Requested : kS_Outside;
}

void CMovieReaderAsync::Read(void* to, ulong size, ulong offset) {
  UpdateAvailable();
  while (true) {
    const ESeek seek = SeekAvailable(offset);
    if (seek == kS_Available) {
      break;
    }
    if (seek == kS_Outside) {
      RefillAllChunks(offset);
      break;
    }
    CThread::YieldCurrentThread();
    UpdateAvailable();
  }
  for (ulong done = 0; done < size;) {
    CThread::YieldCurrentThread();
    UpdateAvailable();
    done += ReadAvailable(static_cast< uchar* >(to) + done, size - done);
  }
}

void CMovieReaderAsync::UpdateAvailable() {
  while (mRequested > 0) {
    int chunk = mAvailable + mFirstChunk;
    chunk -= chunk >= mChunkCount ? mChunkCount : 0;
    const rstl::ncrc_ptr< CFileSystemRequest >& request = mRequests[chunk];
    if (!request->IsComplete()) {
      return;
    }
    --mRequested;
    if (!request->IsSuccessful() && request->GetResult() != NGameFile::EResult(0x10)) {
      RequestFillUnusedChunk(chunk, mFirstOffset + mChunkSize * ulong(long(mAvailable)));
      return;
    }
    ++mAvailable;
  }
}

ulong CMovieReaderAsync::ReadAvailable(void* to, ulong size) {
  ulong left = size;
  while (left != 0 && GetCurrentReadChunkDelta() < mAvailable) {
    const ulong rest = mChunkSize - mReadOffset;
    const ulong now = left <= rest ? left : rest;
    CBasics::FastMemCopy(static_cast< uchar* >(to) + (size - left),
                         mBuffer.get() + mChunkSize * ulong(long(mReadChunk)) + mReadOffset, uint(now));
    if (left >= rest) {
      mReadOffset = 0;
      mReadChunk = (mReadChunk + 1) % mChunkCount;
      RefillOldChunks();
    } else {
      mReadOffset += now;
    }
    left -= now;
  }
  return size - left;
}

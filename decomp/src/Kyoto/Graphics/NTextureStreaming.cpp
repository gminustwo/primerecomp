#include "Kyoto/Graphics/NTextureStreaming.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/FileSystem/NGameFile.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken_NVN.hpp"
#include "Kyoto/Streams/CBufferedCompression.hpp"
#include "Kyoto/Threads/CJob.hpp"
#include "Kyoto/Threads/CJobSubgraph.hpp"
#include "Kyoto/Threads/CSpinLock.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/intrusive_list.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserve_by_doubling.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/stack_paged_allocator.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"

// Only the functions of the namespace itself have names in the game: all other names in here are guesses.
namespace NTextureStreaming {

typedef rstl::tracked_allocator< IAllocator::ECategory(6), IAllocator::kHI_None, 8 > TAllocator;

// Which list a texture is in.
enum EState {
  kS_None = -1,
  kS_Reading,
  kS_ReadingCanceled, // the same for one that nobody wants any longer
  kS_Decompressing,
  kS_DecompressingCanceled,
  kS_Blending,
  kS_Count,
};

// Written by the job.
enum EJobState { kJS_None = -1, kJS_Waiting, kJS_Running, kJS_Done };

struct SEntry {
  typedef rstl::intrusive_list_hook< SEntry, 0, false > TListHook;
  typedef rstl::intrusive_list_hook< SEntry, 1, false > TJobHook;

  SEntry()
  : mTexture(nullptr)
  , mPackedSize(0)
  , mOffset(0)
  , mSize(0)
  , mBlend(1.f)
  , mHandle(kInvalidHandle)
  , mState(kS_None)
  , mJobState(kJS_None)
  , mCanceled(false) {}

  inline EJobState GetJobState() const { return EJobState(__atomic_load_n(&mJobState, __ATOMIC_ACQUIRE)); }
  inline void SetJobState(EJobState state) { __atomic_store_n(&mJobState, int(state), __ATOMIC_RELEASE); }
  inline bool IsCanceled() const { return __atomic_load_n(&mCanceled, __ATOMIC_ACQUIRE); }
  inline void SetCanceled(bool canceled) { __atomic_store_n(&mCanceled, canceled, __ATOMIC_RELEASE); }

  TListHook mListHook;
  TJobHook mJobHook;
  CGraphicsTextureToken_NVN* mTexture;
  rstl::ncrc_ptr< CFileSystemRequest > mRequest;
  rstl::single_ptr< uchar > mPacked;
  uint mPackedSize;
  rstl::ncrc_ptr< IGraphicsPoolAlloc > mMemory;
  uint mOffset; // in the memory
  uint mSize;
  float mBlend; // seconds until only the big sizes are used
  THandle mHandle;
  int mState;
  int mJobState;
  bool mCanceled;
};
CHECK_SIZEOF(SEntry, 0x78);

// The memory goes with the pages.
typedef rstl::single_ptr< SEntry, rstl::no_delete_single_threaded_sp_traits > TEntryPtr;

typedef rstl::intrusive_list< rstl::intrusive_member_hook_accessor< SEntry, SEntry::TListHook, &SEntry::mListHook > >
    TList;
typedef rstl::intrusive_list< rstl::intrusive_member_hook_accessor< SEntry, SEntry::TJobHook, &SEntry::mJobHook > >
    TJobList;

// What the job works on.
struct SDecompressor {
  SDecompressor() : mLock(1), mRunning(false), mCurrent(nullptr) {}

  static const NJobSystem::EJobResult Run(void* self);
  inline void FinishCurrent();

  inline bool IsRunning() const { return __atomic_load_n(&mRunning, __ATOMIC_ACQUIRE); }
  inline void SetRunning(bool running) { __atomic_store_n(&mRunning, running, __ATOMIC_RELEASE); }

  CSpinLock mLock; // of the list
  bool mRunning;
  TJobList mWaiting;
  rstl::optional_object< CBufferedCompression::SDecompressionState > mDecompression;
  SEntry* mCurrent;
};
CHECK_SIZEOF(SDecompressor, 0x78);

class CManager {
public:
  CManager();
  ~CManager();

  void Shutdown();
  void Tick(CGraphicsDevice_NVN& device, float dt);
  THandle Register(CGraphicsTextureToken_NVN* texture, rstl::ncrc_ptr< CFileSystemRequest >&& request,
                   rstl::single_ptr< uchar >&& data, uint packedSize, const rstl::ncrc_ptr< IGraphicsPoolAlloc >& memory,
                   uint offset, uint size);
  void Free(THandle handle);

private:
  void UpdateReading();
  void UpdateReadingCanceled();
  void UpdateDecompressing(CGraphicsDevice_NVN& device);
  void UpdateDecompressingCanceled();
  void UpdateBlending(CGraphicsDevice_NVN& device, float dt);
  void Recycle(SEntry& entry);
  static inline bool IsJobNeeded(const TList& list);

  inline void StartJob() {
    mJob.PerformReset();
    NJobSystem::default_priority_manager().Enqueue(mJob);
  }
  inline void Move(SEntry& entry, EState from, EState to) {
    mLists[from].remove(entry);
    mLists[to].push_back(entry);
    entry.mState = to;
  }

  rstl::stack_paged_allocator< TAllocator, 8 > mMemory;
  rstl::vector< TEntryPtr, TAllocator > mEntries; // by handle
  rstl::vector< THandle, TAllocator > mFree;
  TList mLists[kS_Count];
  SDecompressor mDecompressor;
  NJobSystem::CBasicJob mJob;
};
CHECK_SIZEOF(CManager, 0x178);

static CManager* spManager;

static const float kJobSeconds = 0.001f;
static const int kBytesAtOnce = 0x400;
static const float kLevelsPerSecond = 4.f;

inline void SDecompressor::FinishCurrent() {
  mCurrent->SetJobState(kJS_Done);
  mDecompression.clear();
  mCurrent = nullptr;
}

const NJobSystem::EJobResult SDecompressor::Run(void* data) {
  SDecompressor& self = *static_cast< SDecompressor* >(data);
  const CStopwatch watch;
  while (watch.GetElapsedTime() < kJobSeconds) {
    if (self.mCurrent != nullptr && self.mCurrent->IsCanceled()) {
      self.FinishCurrent();
    }
    if (self.mDecompression.valid()) {
      CBufferedCompression::DecompressBuffer(*self.mDecompression, uint(kBytesAtOnce));
      if (self.mDecompression->IsDone()) {
        self.FinishCurrent();
      }
      continue;
    }
    if (!self.mLock.TryLock()) {
      continue;
    }
    if (self.mWaiting.empty()) {
      self.mLock.Unlock();
      self.SetRunning(false);
      return NJobSystem::kJR_Done;
    }
    SEntry& entry = *self.mWaiting.first();
    self.mWaiting.remove(entry);
    self.mLock.Unlock();
    const uchar* const from = entry.mPacked.get();
    uchar* const to = static_cast< uchar* >(entry.mMemory->GetPointer()) + entry.mOffset;
    self.mCurrent = &entry;
    entry.SetJobState(kJS_Running);
    self.mDecompression.emplace(from, entry.mPackedSize, to, entry.mSize);
  }
  return NJobSystem::kJR_Again;
}

CManager::CManager() : mMemory(sizeof(SEntry) * 256), mJob(NJobSystem::EJobClass(2), &SDecompressor::Run, &mDecompressor) {
  mEntries.reserve(256);
  mFree.reserve(256);
}

CManager::~CManager() {}

inline bool CManager::IsJobNeeded(const TList& list) {
  for (const SEntry* entry = list.first(); entry != nullptr; entry = TList::next(*entry)) {
    if (entry->GetJobState() != kJS_None) {
      return true;
    }
  }
  return false;
}

void CManager::Shutdown() {
  for (SEntry* entry = mLists[kS_Reading].first(); entry != nullptr; entry = TList::next(*entry)) {
    NGameFile::cancel_read_request(entry->mRequest);
  }
  for (SEntry* entry = mLists[kS_ReadingCanceled].first(); entry != nullptr; entry = TList::next(*entry)) {
    NGameFile::cancel_read_request(entry->mRequest);
  }
  while (IsJobNeeded(mLists[kS_Decompressing]) || IsJobNeeded(mLists[kS_DecompressingCanceled])) {
    if (!mDecompressor.IsRunning()) {
      StartJob();
    }
    NJobSystem::default_priority_manager().ProcessUntilJobComplete(mJob, NJobSystem::TJobClasses(NJobSystem::EJobClass(2)));
  }
  for (TList& list : mLists) {
    list.clear();
  }
  mFree.clear();
  mEntries.clear();
}

void CManager::UpdateReading() {
  while (SEntry* const entry = mLists[kS_Reading].first()) {
    if (!entry->mRequest->IsComplete()) {
      break;
    }
    entry->mRequest = rstl::ncrc_ptr< CFileSystemRequest >();
    entry->SetCanceled(false);
    Move(*entry, kS_Reading, kS_Decompressing);
  }
}

void CManager::UpdateReadingCanceled() {
  while (SEntry* const entry = mLists[kS_ReadingCanceled].first()) {
    if (!entry->mRequest->IsComplete()) {
      break;
    }
    mLists[kS_ReadingCanceled].remove(*entry);
    Recycle(*entry);
  }
}

void CManager::UpdateDecompressing(CGraphicsDevice_NVN& device) {
  for (SEntry* entry = mLists[kS_Decompressing].first(); entry != nullptr;) {
    switch (entry->GetJobState()) {
    case kJS_None:
      // Again and again until the job doesn't have the list.
      if (mDecompressor.mLock.TryLock()) {
        entry->SetJobState(kJS_Waiting);
        mDecompressor.mWaiting.push_back(*entry);
        mDecompressor.mLock.Unlock();
      }
      break;
    case kJS_Done: {
      entry->mPacked.reset(nullptr);
      entry->mMemory.MakeNull();
      entry->SetJobState(kJS_None);
      entry->SetCanceled(false);
      entry->mTexture->NotifyStreamingDataPresent(device);
      entry->mTexture->NotifyStreamingBlendLodLevel(device, 3);
      SEntry* const next = TList::next(*entry);
      Move(*entry, kS_Decompressing, kS_Blending);
      entry = next;
      break;
    }
    default:
      entry = TList::next(*entry);
      break;
    }
  }
}

void CManager::UpdateDecompressingCanceled() {
  for (SEntry* entry = mLists[kS_DecompressingCanceled].first(); entry != nullptr;) {
    SEntry* const next = TList::next(*entry);
    if (entry->GetJobState() == kJS_Done) {
      entry->SetJobState(kJS_None);
      mLists[kS_DecompressingCanceled].remove(*entry);
      Recycle(*entry);
    }
    entry = next;
  }
}

void CManager::UpdateBlending(CGraphicsDevice_NVN& device, float dt) {
  TList& list = mLists[kS_Blending];
  if (list.empty()) {
    return;
  }
  for (SEntry* entry = list.first(); entry != nullptr; entry = TList::next(*entry)) {
    const uchar before = uchar(int(entry->mBlend * kLevelsPerSecond));
    entry->mBlend = __builtin_fmaxf(entry->mBlend - dt, 0.f);
    const uchar after = uchar(int(entry->mBlend * kLevelsPerSecond));
    if (before != after) {
      entry->mTexture->NotifyStreamingBlendLodLevel(device, after);
    }
  }
  while (SEntry* const entry = list.first()) {
    if (entry->mBlend > 0.f) {
      break;
    }
    entry->mTexture->NotifyStreamingBlendLodLevel(device, 0xff);
    entry->mTexture->SetStreamingHandle(kInvalidHandle);
    list.remove(*entry);
    Recycle(*entry);
  }
}

void CManager::Tick(CGraphicsDevice_NVN& device, float dt) {
  UpdateReading();
  UpdateReadingCanceled();
  UpdateDecompressing(device);
  UpdateDecompressingCanceled();
  UpdateBlending(device, dt);
  if ((!mLists[kS_Decompressing].empty() || !mLists[kS_DecompressingCanceled].empty()) && !mDecompressor.IsRunning()) {
    mDecompressor.SetRunning(true);
    StartJob();
  }
}

void CManager::Recycle(SEntry& entry) {
  rstl::reserve_by_doubling_for_push_back(mFree);
  mFree.push_back(entry.mHandle);
  entry.~SEntry();
  ::new (&entry) SEntry();
}

THandle CManager::Register(CGraphicsTextureToken_NVN* texture, rstl::ncrc_ptr< CFileSystemRequest >&& request,
                           rstl::single_ptr< uchar >&& data, uint packedSize,
                           const rstl::ncrc_ptr< IGraphicsPoolAlloc >& memory, uint offset, uint size) {
  THandle handle;
  if (!mFree.empty()) {
    handle = mFree.back();
    mFree.pop_back();
  } else {
    SEntry* entry;
    mMemory.allocate(entry, 1);
    ::new (entry) SEntry();
    rstl::reserve_by_doubling_for_push_back(mEntries);
    mEntries.push_back(TEntryPtr(entry));
    handle = THandle(mEntries.size() - 1);
  }
  SEntry& entry = *mEntries[handle];
  entry.mTexture = texture;
  entry.mRequest = rstl::move(request);
  entry.mPacked = rstl::move(data);
  entry.mPackedSize = packedSize;
  entry.mMemory = memory;
  entry.mOffset = offset;
  entry.mSize = size;
  entry.mHandle = handle;
  entry.mBlend = 1.f;
  entry.mState = kS_Reading;
  mLists[kS_Reading].push_back(entry);
  return handle;
}

void CManager::Free(THandle handle) {
  if (handle == kInvalidHandle) {
    return;
  }
  SEntry& entry = *mEntries[handle];
  if (entry.mState == kS_None) {
    return;
  }
  EState state = kS_None;
  switch (entry.mState) {
  case kS_Reading:
    if (!entry.mRequest->PostCancelRequest()) {
      state = kS_ReadingCanceled;
    }
    break;
  case kS_Decompressing:
    if (entry.GetJobState() != kJS_None) {
      entry.SetCanceled(true);
      state = kS_DecompressingCanceled;
    }
    break;
  case kS_Blending:
    entry.mPacked.reset(nullptr);
    entry.mMemory.MakeNull();
    break;
  default:
    break;
  }
  mLists[entry.mState].remove(entry);
  entry.mState = state;
  if (state == kS_None) {
    Recycle(entry);
  } else {
    mLists[state].push_back(entry);
  }
}

bool initialize_system() {
  if (spManager == nullptr) {
    spManager = NEW CManager();
  }
  return true;
}

bool shutdown_system() {
  if (spManager != nullptr) {
    spManager->Shutdown();
    delete spManager;
    spManager = nullptr;
  }
  return true;
}

void tick_streaming_entries(CGraphicsDevice_NVN& device, float dt) {
  if (spManager != nullptr) {
    spManager->Tick(device, dt);
  }
}

THandle register_streaming_entry(CGraphicsTextureToken_NVN* texture, rstl::ncrc_ptr< CFileSystemRequest >&& request,
                                 rstl::single_ptr< uchar >&& data, uint packedSize,
                                 const rstl::ncrc_ptr< IGraphicsPoolAlloc >& memory, uint offset, uint size) {
  return spManager != nullptr ? spManager->Register(texture, rstl::move(request), rstl::move(data), packedSize, memory,
                                                    offset, size)
                              : kInvalidHandle;
}

void free_streaming_entry(THandle handle) {
  if (spManager != nullptr) {
    spManager->Free(handle);
  }
}

} // namespace NTextureStreaming

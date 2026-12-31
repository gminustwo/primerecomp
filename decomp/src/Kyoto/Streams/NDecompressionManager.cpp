#include "Kyoto/Streams/NDecompressionManager.hpp"

#include "Kyoto/Streams/CBufferedCompression.hpp"
#include "Kyoto/Threads/CJob.hpp"
#include "Kyoto/Threads/CJobProcessor.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "rstl/intrusive_list.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector_grow.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"

namespace NDecompressionManager {

// The names of the classes, of their fields and of the variables are guesses.
namespace {
const NJobSystem::EJobClass kDecompression = NJobSystem::EJobClass(2);
const int kDecompressionMask = 1 << kDecompression;

class CDecompressionJob : public NJobSystem::CJob {
public:
  CDecompressionJob() : CJob(kDecompression, 0, 0), mRequest(), mHandle{-1} {}
  ~CDecompressionJob() override { (void)0; } // the game's has code of its own

  NJobSystem::EJobResult PerformJob() override {
    CBufferedCompression::DecompressBuffer(mRequest.mSource, mRequest.mSourceLen, mRequest.mDest, mRequest.mDestLen);
    return NJobSystem::kJR_Done;
  }

  SRequest mRequest;
  THandle mHandle; // its place in the list of all
  rstl::intrusive_list_hook< CDecompressionJob, 0, true > mFreeHook;
};
CHECK_SIZEOF(CDecompressionJob, 0x78);

typedef rstl::intrusive_list_hook< CDecompressionJob, 0, true > TFreeHook;
typedef rstl::intrusive_list<
    rstl::intrusive_member_hook_accessor< CDecompressionJob, TFreeHook, &CDecompressionJob::mFreeHook > >
    TFreeList;
typedef rstl::tracked_allocator< IAllocator::ECategory(22), IAllocator::EHint(0), 8 > TManagerAllocator;

struct SManager {
  inline SManager()
  : mManager(rstl::allocate_ncrc_ptr< NJobSystem::CJobManager >(TManagerAllocator()))
  , mRenderCore(mManager, rstl::string_l("Decompression-RenderCore"), CThread::kRH_Core1, CThread::kP_Low)
  , mGameCore(mManager, rstl::string_l("Decompression-GameCore"), CThread::kRH_Core0, CThread::kP_Low)
  , mMutex(CMutex::kR_No) {}

  inline bool IsComplete(const THandle* handles, uint count) const {
    for (uint i = 0; i < count; ++i) {
      if (!mJobs[uint(handles[i].mValue)]->IsComplete()) {
        return false;
      }
    }
    return true;
  }

  rstl::vector< rstl::single_ptr< CDecompressionJob > > mJobs;
  TFreeList mFree;
  rstl::ncrc_ptr< NJobSystem::CJobManager > mManager;
  NJobSystem::CJobProcessor mRenderCore;
  NJobSystem::CJobProcessor mGameCore;
  CMutex mMutex;
};
CHECK_SIZEOF(SManager, 0x2f8);

bool sAsync;
SManager* sManager;
} // namespace

void initialize() {
  if (sManager == nullptr) {
    SManager* const manager = NEW SManager();
    sAsync = true;
    sManager = manager;
  }
}

void shutdown() {
  if (sManager != nullptr) {
    delete sManager;
    sManager = nullptr;
  }
}

void enable_async_decompression(bool enable) { sAsync = enable; }

bool is_async_decompression_is_enabled() { return sManager != nullptr && sAsync; }

bool is_decompression_complete(const THandle* handles, uint count) {
  SManager* const manager = sManager;
  if (manager == nullptr) {
    return false;
  }
  manager->mMutex.Lock();
  const bool complete = manager->IsComplete(handles, count);
  manager->mMutex.Unlock();
  return complete;
}

THandle async_decompress(SRequest& request) {
  SManager* const manager = sManager;
  if (manager == nullptr) {
    return THandle{-1};
  }
  manager->mMutex.Lock();
  if (manager->mFree.empty()) {
    CDecompressionJob* const added = NEW CDecompressionJob();
    added->mHandle.mValue = manager->mJobs.size();
    manager->mFree.push_back(*added);
    rstl::make_room(manager->mJobs);
    manager->mJobs.push_back(rstl::single_ptr< CDecompressionJob >(added));
  }
  CDecompressionJob& last = *manager->mFree.last();
  const uint index = uint(last.mHandle.mValue);
  manager->mFree.remove(last);
  rstl::single_ptr< CDecompressionJob >& job = manager->mJobs[index];
  job->PerformReset();
  job->mRequest = request;
  manager->mManager->Enqueue(*job);
  const THandle handle = job->mHandle;
  manager->mMutex.Unlock();
  return handle;
}

void free_async_decompress_handles(const THandle* handles, uint count) {
  SManager* const manager = sManager;
  if (manager != nullptr) {
    manager->mMutex.Lock();
    for (uint i = 0; i < count; ++i) {
      manager->mFree.push_back(*manager->mJobs[uint(handles[i].mValue)]);
    }
    manager->mMutex.Unlock();
  }
}

void wait_until_decompression_complete(const THandle* handles, uint count) {
  SManager* const manager = sManager;
  if (count == 0 || manager == nullptr) {
    return;
  }
  manager->mRenderCore.SetThreadPriority(CThread::kP_Highest);
  manager->mGameCore.SetThreadPriority(CThread::kP_Highest);
  for (;;) {
    manager->mMutex.Lock();
    const bool complete = manager->IsComplete(handles, count);
    manager->mMutex.Unlock();
    if (complete) {
      break;
    }
    manager->mManager->ProcessOneJob(NJobSystem::TJobClasses(kDecompressionMask));
  }
  manager->mRenderCore.SetThreadPriority(CThread::kP_Low);
  manager->mGameCore.SetThreadPriority(CThread::kP_Low);
}

void sync_decompress_assist() {
  if (sManager != nullptr) {
    sManager->mManager->ProcessOneJob(NJobSystem::TJobClasses(kDecompressionMask));
  }
}

} // namespace NDecompressionManager

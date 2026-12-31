#include "Kyoto/Alloc/CMemory.hpp"

#include "Kyoto/Alloc/CGameAllocator.hpp"
#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Alloc/CMemorySys.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Threads/CReaderWriterLock.hpp"
#include "Kyoto/Threads/CThread.hpp"
#include "nn/os.hpp"
#include "rstl/array.hpp"

enum { kHeapBlockSize = 0x200000 };

// A value for each thread that has set one, up to 16 at once.
template < typename T >
class CThreadValues {
public:
  enum { kMaxThreads = 16 };

  inline explicit CThreadValues(const T& none) {
    for (T* it = mValues.begin(); it != mValues.end(); ++it) {
      *it = none;
    }
  }

  inline int Find(CThreadId id) const {
    for (int i = 0; i < kMaxThreads; ++i) {
      if (mThreads[i] == id) {
        return i;
      }
    }
    return -1;
  }

  inline int FindOrAdd(CThreadId id) {
    int index = Find(id);
    if (index == -1) {
      for (int i = 0; i < kMaxThreads; ++i) {
        if (mThreads[i].AtomicallyAssignOnlyIfInvalid(id)) {
          return i;
        }
      }
    }
    return index;
  }

  inline const T& Get(const T& none) const {
    const int index = Find(CThread::GetCurrentThreadId());
    return index != -1 ? mValues[index] : none;
  }

  inline T Exchange(const T& value) {
    T& mine = mValues[FindOrAdd(CThread::GetCurrentThreadId())];
    const T previous = mine;
    mine = value;
    return previous;
  }

  // The thread's place is free again when what comes back is what a thread without one has.
  inline void Restore(const T& value, bool isNone) {
    const int index = Find(CThread::GetCurrentThreadId());
    mValues[index] = value;
    if (isNone) {
      __atomic_thread_fence(__ATOMIC_RELEASE);
      mThreads[index] = CThreadId();
    }
  }

private:
  rstl::array< CThreadId, kMaxThreads > mThreads;
  rstl::array< T, kMaxThreads > mValues;
};

static const CGameAllocator::CLayers skGameLayers(0x4b);
static CReaderWriterLock sUnusedLock; // never used in this version; the name is a guess
static CGameAllocator sGameAllocator("GameAllocator", skGameLayers);
static CThreadValues< IAllocator::EHint > sHints(IAllocator::kHI_None);
// At this point of the start the invalid tag isn't set yet: the values begin as zeros, and what Exchange gives a thread
// the first time doesn't compare as invalid.
static CThreadValues< CObjectTag > sObjectTags(gkInvalidCObjectTag);
static CThreadValues< CMemory::SContextInfo > sContexts((CMemory::SContextInfo()));
static const CMemory::SContextInfo skNoContext;
static CMemorySys::EDebugLayers sDebugLayers = CMemorySys::kDL_Default;

IAllocator* CMemory::mpAllocator;
size_t CMemory::mHeapSize = size_t(-1);
IAllocator* CMemory::mpFailSafeAllocator;
CMemory::SNestedAllocator CMemory::mNestedAllocators[128];
int CMemory::mNumNestedAllocators;
const void* CMemory::mpNestedMemStart;
const void* CMemory::mpNestedMemEnd;

CMemorySys::CMemorySys(IAllocator* allocator, EDebugLayers layers) {
  sDebugLayers = layers;
  PrivateInitialize(allocator);
}

void CMemorySys::PrivateInitialize(IAllocator* allocator) {
  if (allocator == nullptr) {
    allocator = &sGameAllocator;
  }
  const CMemoryPooled::EUsageModel model =
      allocator == &sGameAllocator ? CMemoryPooled::kUM_Game : CMemoryPooled::kUM_Tools;
  CMemory::Startup(*allocator);
  CMemoryPooled::PrivateInit(model, true);
}

IAllocator& CMemorySys::GetGameAllocator() { return sGameAllocator; }

void CMemory::Startup(IAllocator& allocator) {
  if (allocator.Initialize()) {
    __atomic_store_n(&mpAllocator, &allocator, __ATOMIC_RELAXED);
    allocator.Startup();
  }
}

void CMemorySys::PrivateShutdown() { CMemory::Shutdown(); }

void CMemory::Shutdown() {
  CMemoryPooled::PrivateShutdown();
  IAllocator* allocator =
      __atomic_exchange_n(&mpAllocator, static_cast< IAllocator* >(nullptr), __ATOMIC_ACQ_REL);
  if (allocator != nullptr) {
    allocator->Shutdown();
  }
}

CMemorySys::~CMemorySys() { PrivateShutdown(); }

IAllocator* CMemorySys::GetToolsAllocator() { return nullptr; }

CMemorySys::EDebugLayers CMemorySys::GetDebugLayers() { return sDebugLayers; }

void CMemory::SetAllocator(IAllocator& allocator) {
  if (mpAllocator != &allocator) {
    Shutdown();
    Startup(allocator);
  }
}

void* CMemory::Alloc(size_t len, IAllocator::EHint hint, IAllocator::EScope scope, size_t alignment,
                     const char*, const char*) {
  IAllocator* allocator = mpAllocator;
  hint = IAllocator::EHint(GetOverrideAllocationHint() | hint);
  if (hint & IAllocator::kHI_ScopedAllocator) {
    if (IAllocator* scoped = GetScopedAllocator()) {
      allocator = scoped;
    }
  }
  if (allocator == nullptr) {
    return nullptr;
  }
  return allocator->Alloc(len, hint & IAllocator::kHI_Aligned ? alignment : 8, hint, scope, nullptr);
}

void* CMemory::Realloc(void* ptr, size_t len, IAllocator::EHint hint, IAllocator::EScope scope,
                       size_t alignment, const char* file, const char* type) {
  void* result = Alloc(len, hint, scope, alignment, file, type);
  if (ptr != nullptr) {
    if (result != nullptr) {
      const IAllocator* allocator = FindAllocatorForAllocation(ptr);
      const size_t oldLen = allocator != nullptr ? allocator->GetSize(ptr) : len;
      CBasics::FastMemCopy(result, ptr, oldLen > len ? len : oldLen);
    }
    Free(ptr);
  }
  return result;
}

IAllocator* CMemory::FindAllocatorForAllocation(const void* ptr) {
  IAllocator* allocator = sGameAllocator.FindAllocator(ptr);
  return allocator != nullptr ? allocator : mpAllocator;
}

void CMemory::Free(void* ptr) {
  if (ptr != nullptr) {
    if (IAllocator* allocator = FindAllocatorForAllocation(ptr)) {
      allocator->Free(ptr);
    }
  }
}

bool CMemory::ValidatePtr(void*, int) { return true; }

bool CMemory::ReleaseAll() { return mpAllocator->ReleaseAll(); }

IAllocator::EHint CMemory::GetOverrideAllocationHint() { return sHints.Get(IAllocator::kHI_None); }

IAllocator* CMemory::GetScopedAllocator() { return GetScopedObjectTag().mAllocator; }

const uint& CMemory::GetScopedAssetType() { return GetScopedObjectTag().mType; }

const CObjectId& CMemory::GetScopedAssetId() { return GetScopedObjectTag().mId; }

const CObjectId& CMemory::GetScopedRequesterId() { return GetScopedObjectTag().mRequester; }

const CObjectTag& CMemory::GetScopedObjectTag() { return sObjectTags.Get(gkInvalidCObjectTag); }

IAllocator::ECategory CMemory::GetScopedCategory() { return GetScopedContextInfo().mCategory; }

const char* CMemory::GetScopedContext() { return GetScopedContextInfo().mContext; }

const CMemory::SContextInfo& CMemory::GetScopedContextInfo() { return sContexts.Get(skNoContext); }

bool CMemory::AddNestedAllocator(IAllocator* allocator, const void* ptr, size_t len) {
  return sGameAllocator.RegisterAllocator(allocator, ptr, len);
}

bool CMemory::RemoveNestedAllocator(IAllocator* allocator, const void* ptr, size_t len) {
  return sGameAllocator.UnregisterAllocator(allocator, ptr, len);
}

bool CMemory::IsFromNestedAllocator(const void* ptr) {
  return FindAllocatorForAllocation(ptr) != mpAllocator;
}

bool CMemory::QueryInterface(IAllocator::EInterfaceId id, void** out) {
  return mpAllocator->QueryInterface(id, out);
}

IAllocator::IMapped* CMemory::AllocMapped(size_t, IAllocator::EHint, IAllocator::EScope, size_t,
                                          const char*, const char*) {
  return nullptr;
}

void CMemory::FreeMapped(IAllocator::IMapped*) {}

IMappedMemory* CMemory::AllocMappedMemory(size_t len, IAllocator::EHint hint,
                                          IMappedMemory::EType memoryType, IAllocator::EScope,
                                          size_t alignment, const char*, const char*) {
  IAllocator* allocator = mpAllocator;
  hint = IAllocator::EHint(GetOverrideAllocationHint() | hint);
  if (hint & IAllocator::kHI_ScopedAllocator) {
    if (IAllocator* scoped = GetScopedAllocator()) {
      allocator = scoped;
    }
  }
  IAllocatorMappedMemory* mapped = nullptr;
  if (allocator != nullptr && allocator->QueryInterface(IAllocator::kIID_MappedMemory,
                                                        reinterpret_cast< void** >(&mapped))) {
    return mapped->AllocMappedMemory(len, hint & IAllocator::kHI_Aligned ? alignment : 8, hint,
                                     memoryType, nullptr);
  }
  return nullptr;
}

void CMemory::FreeMappedMemory(IMappedMemory* memory) {
  if (memory != nullptr) {
    IAllocator* allocator = FindAllocatorForAllocation(memory);
    IAllocatorMappedMemory* mapped = nullptr;
    if (allocator != nullptr && allocator->QueryInterface(IAllocator::kIID_MappedMemory,
                                                          reinterpret_cast< void** >(&mapped))) {
      mapped->FreeMappedMemory(memory);
    }
  }
}

void CMemory::SetOutOfMemoryCallback(FOutOfMemoryCallback callback, void* context) {
  IAllocatorFailure* failure = nullptr;
  if (mpAllocator->QueryInterface(IAllocator::kIID_Failure, reinterpret_cast< void** >(&failure))) {
    failure->SetOutOfMemoryCallback(callback, context);
  }
}

int CMemory::EnumAllocations(FEnumCallback callback, const void* context, bool all) {
  IAllocatorEnumerate* enumerate = nullptr;
  if (mpAllocator->QueryInterface(IAllocator::kIID_Enumerate,
                                  reinterpret_cast< void** >(&enumerate))) {
    return enumerate->EnumAllocations(callback, context, all);
  }
  return 0;
}

int CMemory::MemoryCheck() { return 0; }

void CMemory::Think(float dt) { mpAllocator->Think(dt); }

void CMemory::PrintAllocations(EHeapFlags, EOptionFlags) {}

void CMemory::PrintAllocations(const IAllocator*, EOptionFlags) {}

void CMemory::DumpAllocations(EHeapFlags, EOptionFlags, const char*) {}

void CMemory::DumpAllocations(const IAllocator*, EOptionFlags, const char*) {}

IAllocatorMetrics::SMetrics CMemory::GetMetrics() {
  IAllocatorMetrics* metrics = nullptr;
  if (mpAllocator->QueryInterface(IAllocator::kIID_Metrics, reinterpret_cast< void** >(&metrics))) {
    return metrics->GetMetrics();
  }
  return IAllocatorMetrics::SMetrics();
}

bool CMemory::CreateNestedHeap(void* ptr, uint len) {
  return mpAllocator->CreateNestedHeap(ptr, len);
}

bool CMemory::CanDestroyNestedHeap() { return mpAllocator->CanDestroyNestedHeap(); }

bool CMemory::DestroyNestedHeap() { return mpAllocator->DestroyNestedHeap(); }

void CMemory::InitHeap() {
  // Nothing says how much there is: narrow it down by asking.
  size_t most = 0;
  size_t tooMuch = 0x180000000;
  size_t len = 0xc0000000;
  do {
    nn::Result result = nn::os::SetMemoryHeapSize(len);
    while (result.GetDescription() == 4 && result.IsFailure()) { // busy
      nn::os::SleepThread(nn::TimeSpan::FromMilliSeconds(10));
      result = nn::os::SetMemoryHeapSize(len);
    }
    if (result.IsSuccess()) {
      most = len;
    } else {
      tooMuch = len;
    }
    len = (tooMuch + most) / 2 & ~size_t(kHeapBlockSize - 1);
  } while (len != most);
  nn::os::SetMemoryHeapSize(most);
  mHeapSize = most;
}

void* CMemory::AllocateHeapBlock(size_t len, size_t& outLen) {
  outLen = (len + kHeapBlockSize - 1) & ~size_t(kHeapBlockSize - 1);
  while (outLen != 0) {
    size_t address;
    if (nn::os::AllocateMemoryBlock(&address, outLen).IsSuccess()) {
      mHeapSize -= outLen;
      return reinterpret_cast< void* >(address);
    }
    outLen -= kHeapBlockSize;
  }
  return nullptr;
}

void CMemory::FreeHeapBlock(void* ptr, size_t len) {
  nn::os::FreeMemoryBlock(reinterpret_cast< size_t >(ptr), len);
}

size_t CMemory::GetLargestHeapBlock() { return mHeapSize; }

CMemory::COverrideAllocationHintPusher::COverrideAllocationHintPusher(IAllocator::EHint hint)
: mPrevious(sHints.Exchange(hint)) {}

CMemory::COverrideAllocationHintPusher::~COverrideAllocationHintPusher() {
  sHints.Restore(mPrevious, mPrevious == IAllocator::kHI_None);
}

CMemory::CScopedAllocatorPusher::CScopedAllocatorPusher(IAllocator* allocator, const uint& type,
                                                        const CObjectId& id,
                                                        const CObjectId& requester)
: mPrevious(sObjectTags.Exchange(CObjectTag(type, id, requester, allocator))) {}

const CObjectTag& CMemory::CScopedAllocatorPusher::PreviousObjectTag() { return mPrevious; }

CMemory::CScopedAllocatorPusher::~CScopedAllocatorPusher() {
  sObjectTags.Restore(mPrevious, mPrevious.GetType() == gkInvalidCObjectTag.GetType() &&
                                     mPrevious.GetId() == gkInvalidCObjectTag.GetId() &&
                                     mPrevious.GetRequester() == gkInvalidCObjectTag.GetRequester() &&
                                     mPrevious.GetAllocator() == nullptr);
}

CMemory::CScopedContextPusher::CScopedContextPusher(IAllocator::ECategory category,
                                                    const char* context)
: mPrevious(sContexts.Exchange(SContextInfo(category, context))) {}

const CMemory::SContextInfo& CMemory::CScopedContextPusher::PreviousContextInfo() {
  return mPrevious;
}

CMemory::CScopedContextPusher::~CScopedContextPusher() {
  sContexts.Restore(mPrevious, mPrevious.mCategory == IAllocator::kCA_None &&
                                   mPrevious.mContext == nullptr);
}

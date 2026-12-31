#include "Kyoto/Alloc/CGameAllocator.hpp"

#include "Kyoto/Alloc/CAllocatorList.hpp"
#include "Kyoto/Alloc/CFrameAllocator.hpp"
#include "Kyoto/Alloc/CGameAllocatorHeap.hpp"
#include "Kyoto/Alloc/CGameAllocatorSmall.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Alloc/CMemorySys.hpp"
#include "Kyoto/Alloc/SAllocatorCallbacks.hpp"
#include "Kyoto/Alloc/TAllocatorLock.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "rstl/new.hpp"

enum : size_t {
  kPageShift = 20,
  kPageSize = size_t(1) << kPageShift,
  kSmallHeapRange = size_t(1) << 32, // what one CGameAllocatorSmall can manage
};

// All the memory there is. The heaps themselves lie at its end.
static CFrameAllocator* sFrameAllocator;
static uchar* sMemory;
static size_t sMemorySize;
static int sNumFrameAllocs;

static inline size_t Address(const void* ptr) { return reinterpret_cast< size_t >(ptr); }

static inline void* AllocFrame(size_t len, size_t align = 8) {
  ++sNumFrameAllocs;
  return sFrameAllocator->AllocUpper(len, align);
}

static inline void FreeFrame() { --sNumFrameAllocs; } // the memory comes back when all is over

static inline bool IsInMemory(const void* ptr, size_t len) {
  return ptr != nullptr && len != 0 && sMemory <= ptr &&
         sMemory + sMemorySize >= static_cast< const uchar* >(ptr) + len &&
         ((Address(ptr) | len) & (kPageSize - 1)) == 0;
}

CGameAllocator::CHeapTable::CHeapTable() : mHeaps(nullptr) {}

inline bool CGameAllocator::CHeapTable::InitializeInline() {
  if (mHeaps == nullptr && sMemory != nullptr && sMemorySize != 0 &&
      ((Address(sMemory) | sMemorySize) & (kPageSize - 1)) == 0) {
    const size_t len = (sMemorySize + kPageSize - 1) >> kPageShift;
    if (void* heaps = AllocFrame(len)) {
      mHeaps = static_cast< uchar* >(heaps);
      const uchar none = kHE_Invalid;
      CBasics::FastMemFill(heaps, len, &none, sizeof(none));
      return true;
    }
  }
  return false;
}

bool CGameAllocator::CHeapTable::Initialize() { return InitializeInline(); }

inline void CGameAllocator::CHeapTable::ShutdownInline() {
  if (mHeaps != nullptr) {
    FreeFrame();
    mHeaps = nullptr;
  }
}

void CGameAllocator::CHeapTable::Shutdown() { ShutdownInline(); }

inline bool CGameAllocator::CHeapTable::SetInline(const void* ptr, size_t len, EHeap heap) {
  if (mHeaps != nullptr && IsInMemory(ptr, len)) {
    const uchar value = static_cast< uchar >(heap);
    CBasics::FastMemFill(mHeaps + ((Address(ptr) - Address(sMemory)) >> kPageShift),
                         len >> kPageShift, &value, sizeof(value));
    return true;
  }
  return false;
}

bool CGameAllocator::CHeapTable::Set(const void* ptr, size_t len, EHeap heap) {
  return SetInline(ptr, len, heap);
}

inline IAllocator::EHeap CGameAllocator::CHeapTable::GetInline(const void* ptr) const {
  return static_cast< EHeap >(mHeaps[(Address(ptr) - Address(sMemory)) >> kPageShift]);
}

IAllocator::EHeap CGameAllocator::CHeapTable::Get(const void* ptr) const { return GetInline(ptr); }

CGameAllocator::CGameAllocator(const char* name, CLayers layers)
: mName(name != nullptr ? name : "CGameAllocator")
, mLayers(layers)
, mAllocators()
, mOutOfMemoryCallback(nullptr)
, mOutOfMemoryContext(nullptr)
, mOutOfMemory(false) {}

CGameAllocator::~CGameAllocator() {}

bool CGameAllocator::RegisterAllocator(const IAllocator* allocator, const void* ptr, size_t len) {
  return mAllocatorTable.Set(ptr, len, allocator);
}

bool CGameAllocator::UnregisterAllocator(const IAllocator*, const void* ptr, size_t len) {
  return mAllocatorTable.Set(ptr, len, nullptr);
}

IAllocator* CGameAllocator::FindAllocator(const void* ptr) const {
  return mAllocatorTable.Get(ptr);
}

bool CGameAllocator::Initialize() {
  size_t len = 0;
  uchar* memory =
      static_cast< uchar* >(CMemory::AllocateHeapBlock(CMemory::GetLargestHeapBlock(), len));
  uchar* frame = reinterpret_cast< uchar* >((Address(memory) + len - sizeof(CFrameAllocator)) & ~size_t(7));
  if (memory > frame) {
    CMemory::FreeHeapBlock(memory, len);
  } else {
    sFrameAllocator = new (frame) CFrameAllocator(memory, frame - memory);
    sMemory = memory;
    sNumFrameAllocs = 0;
    sMemorySize = len;
  }
  const size_t tableLen = CMemoryAllocatorTable::CalcTableMemSize(sMemorySize);
  if (void* table = AllocFrame(tableLen)) {
    mAllocatorTable.Initialize(sMemory, sMemorySize, table, tableLen);
  }
  mHeapTable.InitializeInline();
  CreateDefaultHeap();
  CreatePooledHeap();
  for (IAllocator* allocator : mAllocators) {
    if (allocator != nullptr) {
      allocator->Initialize();
    }
  }
  mInitialized = true;
  return true;
}

// Puts a lock around a heap where the layers ask for one.
static inline IAllocator* AddLayers(IAllocator* heap, short layers) {
  CMemorySys::GetDebugLayers(); // nothing comes of it here
  if (layers != 0 && (layers & (1 << CGameAllocator::kLA_Lock | 1 << CGameAllocator::kLA_NoLock)) ==
                         1 << CGameAllocator::kLA_Lock) {
    CAllocatorLayer* lock;
    if (layers & 1 << CGameAllocator::kLA_BusyLock) {
      lock = ::new (AllocFrame(sizeof(TBusyLock))) TBusyLock;
    } else {
      lock = ::new (AllocFrame(sizeof(TNonRecursiveLock))) TNonRecursiveLock;
    }
    return lock->Link(heap, CAllocatorLayer::kLOLA_No);
  }
  return heap;
}

bool CGameAllocator::CreateDefaultHeap() {
  if (mAllocators[kHE_Default] == nullptr) {
    if (void* memory = AllocFrame(sizeof(CGameAllocatorHeap))) {
      mAllocators[kHE_Default] =
          AddLayers(new (memory) CGameAllocatorHeap("Default"), mLayers.GetBits());
    }
  }
  return mAllocators[kHE_Default] != nullptr;
}

bool CGameAllocator::CreateDebugHeap() { return mAllocators[kHE_Debug] != nullptr; }

static inline bool NeedsSeveralSmallHeaps() {
  return (Address(sMemory) & ~(kPageSize - 1)) + kSmallHeapRange < Address(sMemory) + sMemorySize;
}

bool CGameAllocator::CreatePooledHeap() {
  if (mAllocators[kHE_Pooled] == nullptr) {
    uchar* start = reinterpret_cast< uchar* >(Address(sMemory) & ~(kPageSize - 1));
    IAllocator* heap;
    if (NeedsSeveralSmallHeaps()) {
      void* memory = AllocFrame(sizeof(CAllocatorList));
      if (memory == nullptr) {
        return mAllocators[kHE_Pooled] != nullptr;
      }
      CAllocatorList* list = new (memory) CAllocatorList("Pooled");
      for (; start < sMemory + sMemorySize; start += kSmallHeapRange) {
        if (void* node = AllocFrame(sizeof(SAllocatorNode))) {
          if (void* small = AllocFrame(sizeof(CGameAllocatorSmall))) {
            new (small) CGameAllocatorSmall(start, start + kSmallHeapRange, nullptr,
                                            mAllocators[kHE_Debug]);
            list->PushBack(*new (node) SAllocatorNode(static_cast< CGameAllocatorSmall* >(small)));
          } else {
            FreeFrame();
          }
        }
      }
      heap = list;
    } else {
      void* memory = AllocFrame(sizeof(CGameAllocatorSmall));
      if (memory == nullptr) {
        return mAllocators[kHE_Pooled] != nullptr;
      }
      heap = new (memory)
          CGameAllocatorSmall(start, start + kSmallHeapRange, "Pooled", mAllocators[kHE_Debug]);
    }
    mAllocators[kHE_Pooled] = AddLayers(heap, mLayers.GetBits() & ~0x150);
  }
  return mAllocators[kHE_Pooled] != nullptr;
}

bool CGameAllocator::CreateNestedHeap() { return mAllocators[kHE_Nested] != nullptr; }

void CGameAllocator::Startup() {
  for (IAllocator* allocator : mAllocators) {
    if (allocator != nullptr) {
      allocator->Startup();
    }
  }
  ExpandDefaultHeap(sFrameAllocator->GetAvailable(kPageSize));
  ExpandPooledHeap(0x13500000);
}

bool CGameAllocator::ExpandDebugHeap(size_t) { return false; }

bool CGameAllocator::ExpandDefaultHeap(size_t len) {
  if (auto* heap =
          QueryAllocator< IAllocatorExpandable >(mAllocators[kHE_Default], kIID_Expandable)) {
    if (void* memory = AllocFrame(len, kPageSize)) {
      if (mHeapTable.SetInline(memory, len, kHE_Default)) {
        if (heap->Expand(memory, len)) {
          return true;
        }
        mHeapTable.SetInline(memory, len, kHE_Invalid);
      }
      FreeFrame();
    }
  }
  return false;
}

bool CGameAllocator::ExpandPooledHeap(size_t len) {
  if (auto* heap =
          QueryAllocator< IAllocatorExpandable >(mAllocators[kHE_Pooled], kIID_Expandable)) {
    SDebugInfo info(len, kPageSize, "NA", "PooledHeapExpansion", kCA_Expansion);
    if (void* memory = mAllocators[kHE_Default]->Alloc(
            len, kPageSize, EHint(kHI_TopOfHeap | kHI_Aligned), kSC_Default, &info)) {
      if (mHeapTable.SetInline(memory, len, kHE_Pooled)) {
        if (heap->Expand(memory, len)) {
          return true;
        }
        mHeapTable.SetInline(memory, len, kHE_Default);
      }
      mAllocators[kHE_Default]->Free(memory);
    }
  }
  return false;
}

// Takes back what AddLayers and the heaps' creation made.
inline void CGameAllocator::DestroyHeap(IAllocator* allocator) {
  if (allocator == nullptr) {
    return;
  }
  const short layers = mLayers.GetBits();
  CMemorySys::GetDebugLayers();
  IAllocator* heap = allocator;
  if ((layers & (1 << kLA_Lock | 1 << kLA_NoLock)) == 1 << kLA_Lock) {
    CAllocatorLayer* lock = static_cast< CAllocatorLayer* >(allocator);
    heap = lock->GetLinked();
    lock->Link(nullptr, CAllocatorLayer::kLOLA_No);
    lock->~CAllocatorLayer();
    FreeFrame();
  }
  if (allocator == mAllocators[kHE_Pooled] && NeedsSeveralSmallHeaps()) {
    CAllocatorList* list = static_cast< CAllocatorList* >(heap);
    while (SAllocatorNode* node = list->PopFront()) {
      if (node->mAllocator != nullptr) {
        node->mAllocator->~IAllocator();
        FreeFrame();
      }
      FreeFrame();
    }
  }
  heap->~IAllocator();
  FreeFrame();
}

void CGameAllocator::Shutdown() {
  CollapsePooledHeap();
  CollapseDefaultHeap();
  for (IAllocator* allocator : mAllocators) {
    if (allocator != nullptr) {
      allocator->Shutdown();
    }
  }
  for (IAllocator* allocator : mAllocators) {
    DestroyHeap(allocator);
  }
  CBasics::FastZeroMemory(mAllocators, sizeof(mAllocators));
  mHeapTable.ShutdownInline();
  if (mAllocatorTable.Shutdown() != nullptr) {
    FreeFrame();
  }
  if (sFrameAllocator != nullptr) {
    CMemory::FreeHeapBlock(sMemory, sMemorySize);
    sNumFrameAllocs = 0;
    sFrameAllocator = nullptr;
    sMemory = nullptr;
    sMemorySize = 0;
  }
  mInitialized = false;
}

bool CGameAllocator::CollapsePooledHeap() {
  auto* heap = QueryAllocator< IAllocatorExpandable >(mAllocators[kHE_Pooled], kIID_Expandable);
  if (heap == nullptr) {
    return true;
  }
  size_t len = 0;
  while (void* memory = heap->Contract(&len)) {
    mHeapTable.SetInline(memory, len, kHE_Default);
    mAllocators[kHE_Default]->Free(memory);
  }
  return !heap->HasExpansions();
}

bool CGameAllocator::CollapseDefaultHeap() {
  auto* heap = QueryAllocator< IAllocatorExpandable >(mAllocators[kHE_Default], kIID_Expandable);
  if (heap == nullptr) {
    return true;
  }
  size_t len = 0;
  while (void* memory = heap->Contract(&len)) {
    mHeapTable.SetInline(memory, len, kHE_Invalid);
    FreeFrame();
  }
  return !heap->HasExpansions();
}

bool CGameAllocator::CollapseDebugHeap() { return true; }

void* CGameAllocator::Alloc(size_t len, size_t align, EHint hint, EScope scope, SDebugInfo* info) {
  const size_t largestSmall = CGameAllocatorSmall::GetLargestPossibleSize();
  void* ptr;
  if (largestSmall >= len) {
    ptr = mAllocators[kHE_Pooled]->Alloc(len, align, hint, scope, info);
    if (ptr != nullptr) {
      return ptr;
    }
    if (ExpandPooledHeap(0x1000000) || ExpandPooledHeap(0x800000) || ExpandPooledHeap(0x400000) ||
        ExpandPooledHeap(0x200000) || ExpandPooledHeap(0x100000)) {
      ptr = mAllocators[kHE_Pooled]->Alloc(len, align, hint, scope, info);
    }
  } else {
    ptr = mAllocators[kHE_Default]->Alloc(len, align, hint, scope, info);
  }
  if ((hint & kHI_MayFail) || ptr != nullptr) {
    return ptr;
  }
  if (hint & kHI_AnyHeap) {
    return Alloc(len, align, EHint(hint & ~kHI_AnyHeap), scope, info);
  }
  if (largestSmall >= len) {
    ptr = mAllocators[kHE_Default]->Alloc(len, align, hint, scope, info);
    if (ptr != nullptr) {
      return ptr;
    }
  }
  if (mOutOfMemory || mOutOfMemoryCallback == nullptr) {
    return nullptr;
  }
  mOutOfMemory = true;
  const long alignment = static_cast< int >(align);
  const size_t needed = ((len + alignment - 1) & -alignment) + 0x80;
  while (ptr == nullptr && mOutOfMemoryCallback(mOutOfMemoryContext, needed)) {
    ptr = Alloc(len, align, hint, scope, info);
  }
  mOutOfMemory = false;
  return ptr;
}

IAllocator::EHeap CGameAllocator::GetDesiredHeap(size_t len, size_t, EHint) const {
  return CGameAllocatorSmall::GetLargestPossibleSize() >= len ? kHE_Pooled : kHE_Default;
}

bool CGameAllocator::Free(void* ptr) { return mAllocators[mHeapTable.GetInline(ptr)]->Free(ptr); }

IAllocator* CGameAllocator::Allocator(const void* ptr) const {
  return mAllocators[mHeapTable.GetInline(ptr)];
}

bool CGameAllocator::Contains(const void* ptr) const {
  return mAllocators[kHE_Default]->Contains(ptr);
}

size_t CGameAllocator::GetSize(const void* ptr) const {
  return mAllocators[mHeapTable.GetInline(ptr)]->GetSize(ptr);
}

const IAllocator* CGameAllocator::GetAllocator(const void* ptr) const {
  return mAllocators[mHeapTable.GetInline(ptr)];
}

IAllocator::SDebugInfo CGameAllocator::GetDebugInfo(const void* ptr) const {
  return mAllocators[mHeapTable.GetInline(ptr)]->GetDebugInfo(ptr);
}

bool CGameAllocator::ReleaseAll() {
  mAllocators[kHE_Pooled]->ReleaseAll();
  mAllocators[kHE_Default]->ReleaseAll();
  return true;
}

bool CGameAllocator::QueryInterface(EInterfaceId id, void** out) {
  switch (id) {
  case kIID_Context:
    *out = static_cast< IAllocatorContext* >(this);
    return true;
  case kIID_Enumerate:
    *out = static_cast< IAllocatorEnumerate* >(this);
    return true;
  case kIID_Failure:
    *out = static_cast< IAllocatorFailure* >(this);
    return true;
  case kIID_HeapMetrics:
    *out = static_cast< IAllocatorHeapMetrics* >(this);
    return true;
  case kIID_Metrics:
    *out = static_cast< IAllocatorMetrics* >(this);
    return true;
  case kIID_Statistics:
    *out = static_cast< IAllocatorStatistics* >(this);
    return true;
  default:
    *out = nullptr;
    return false;
  }
}

bool CGameAllocator::CreateNestedHeap(void*, uint) { return false; }

bool CGameAllocator::CanDestroyNestedHeap() { return true; }

bool CGameAllocator::DestroyNestedHeap() { return true; }

void CGameAllocator::SetOutOfMemoryCallback(FOutOfMemoryCallback callback, void* context) {
  mOutOfMemoryCallback = callback;
  mOutOfMemoryContext = context;
}

IAllocatorMetrics::SMetrics CGameAllocator::GetMetrics() const {
  SMetrics result;
  for (IAllocator* allocator : mAllocators) {
    if (auto* metrics = QueryAllocator< IAllocatorHeapMetrics >(allocator, kIID_HeapMetrics)) {
      const SHeapMetrics heap =
          metrics->GetHeapMetrics(IAllocatorHeapMetrics::kAllHeaps, kHMF_None);
      result.x0_ += heap.x64_;
      result.x4_ += heap.x68_;
      result.x8_ += heap.x6c_;
      result.xc_ += heap.x74_;
      result.x10_ += heap.x78_;
      result.x14_ += heap.x7c_;
      result.x1c_ += heap.x70_;
      result.x20_ += heap.x80_;
      result.mHeapSize += heap.mHeapSize;
      result.mUsed += heap.mUsed;
    }
  }
  return result;
}

IAllocatorHeapMetrics::SHeapMetrics&
IAllocatorHeapMetrics::SHeapMetrics::Combine(const SHeapMetrics& other) {
  mHeapSize += other.mHeapSize;
  mNumAllocs += other.mNumAllocs;
  mCurAllocs += other.mCurAllocs;
  x10_ += other.x10_;
  mUsed += other.mUsed;
  mFree += other.mFree;
  mLargestFree = other.mLargestFree < mLargestFree ? mLargestFree : other.mLargestFree;
  mPeakAllocs = other.mPeakAllocs < mPeakAllocs ? mPeakAllocs : other.mPeakAllocs;
  mPeakUsed = other.mPeakUsed < mPeakUsed ? mPeakUsed : other.mPeakUsed;
  mRecentPeakUsed = other.mRecentPeakUsed < mRecentPeakUsed ? mRecentPeakUsed : other.mRecentPeakUsed;
  mSmallestAlloc = mSmallestAlloc < other.mSmallestAlloc ? mSmallestAlloc : other.mSmallestAlloc;
  mLargestAlloc = other.mLargestAlloc < mLargestAlloc ? mLargestAlloc : other.mLargestAlloc;
  // The game's mistake: its own average is gone before it counts, and the number has both already.
  mAverageAlloc = 0;
  const uint numAllocs = other.mNumAllocs + mNumAllocs;
  if (numAllocs != 0) {
    mAverageAlloc = other.mAverageAlloc * other.mNumAllocs / numAllocs;
  }
  mRecentAllocs += other.mRecentAllocs;
  x64_ += other.x64_;
  x68_ += other.x68_;
  x6c_ += other.x6c_;
  x70_ += other.x70_;
  x74_ += other.x74_;
  x78_ += other.x78_;
  x7c_ += other.x7c_;
  x80_ += other.x80_;
  return *this;
}

int CGameAllocator::GetNumHeaps() const { return kHE_Count; }

char* CGameAllocator::GetHeapName(int heap, void* buf, size_t len) const {
  static const char* const skNames[kHE_Count] = {"Default", "Pooled", "Debug", "Nested"};
  char* text = static_cast< char* >(buf);
  if (static_cast< uint >(heap) < kHE_Count) {
    if (auto* metrics =
            QueryAllocator< IAllocatorHeapMetrics >(mAllocators[heap], kIID_HeapMetrics)) {
      return metrics->GetHeapName(IAllocatorHeapMetrics::kAllHeaps, buf, len);
    }
    CBasics::StringizeToBuffer(text, static_cast< uint >(len), "(Null) %s", skNames[heap]);
  } else {
    CBasics::StringizeToBuffer(text, static_cast< uint >(len), "%s", heap < 0 ? "Invalid" : mName);
  }
  return text;
}

IAllocatorHeapMetrics::SHeapMetrics
CGameAllocator::GetHeapMetrics(int heap, EHeapMetricsFlags flags) const {
  SHeapMetrics result;
  if (heap >= kHE_Count) {
    for (IAllocator* allocator : mAllocators) {
      if (auto* metrics = QueryAllocator< IAllocatorHeapMetrics >(allocator, kIID_HeapMetrics)) {
        result.Combine(metrics->GetHeapMetrics(IAllocatorHeapMetrics::kAllHeaps, flags));
      }
    }
  } else if (heap >= 0) {
    if (auto* metrics =
            QueryAllocator< IAllocatorHeapMetrics >(mAllocators[heap], kIID_HeapMetrics)) {
      result = metrics->GetHeapMetrics(IAllocatorHeapMetrics::kAllHeaps, flags);
    }
  }
  return result;
}

int CGameAllocator::GetHeapIndex(const void* ptr) const { return mHeapTable.GetInline(ptr); }

IAllocator::EHeap CGameAllocator::GetHeap(const void* ptr) const {
  return mHeapTable.GetInline(ptr);
}

uint CGameAllocator::GetCategoryCount(ECategory category) const {
  uint result = 0;
  for (IAllocator* allocator : mAllocators) {
    if (auto* context = QueryAllocator< IAllocatorContext >(allocator, kIID_Context)) {
      result += context->GetCategoryCount(category);
    }
  }
  return result;
}

size_t CGameAllocator::GetCategorySize(ECategory category) const {
  size_t result = 0;
  for (IAllocator* allocator : mAllocators) {
    if (auto* context = QueryAllocator< IAllocatorContext >(allocator, kIID_Context)) {
      result += context->GetCategoryCount(category); // the game's mistake: not the size
    }
  }
  return result;
}

uint CGameAllocator::GetHeapCategoryCount(int heap, ECategory category) const {
  if (static_cast< uint >(heap) < kHE_Count) {
    if (auto* context = QueryAllocator< IAllocatorContext >(mAllocators[heap], kIID_Context)) {
      return context->GetCategoryCount(category);
    }
  }
  return 0;
}

size_t CGameAllocator::GetHeapCategorySize(int heap, ECategory category) const {
  if (static_cast< uint >(heap) < kHE_Count) {
    if (auto* context = QueryAllocator< IAllocatorContext >(mAllocators[heap], kIID_Context)) {
      return context->GetCategorySize(category);
    }
  }
  return 0;
}

void CGameAllocator::SetNoLeak(const void* ptr) const {
  if (auto* enumerate = QueryAllocator< IAllocatorEnumerate >(
          mAllocators[mHeapTable.GetInline(ptr)], kIID_Enumerate)) {
    enumerate->SetNoLeak(ptr);
  }
}

void CGameAllocator::ClrNoLeak(const void* ptr) const {
  if (auto* enumerate = QueryAllocator< IAllocatorEnumerate >(
          mAllocators[mHeapTable.GetInline(ptr)], kIID_Enumerate)) {
    enumerate->ClrNoLeak(ptr);
  }
}

bool CGameAllocator::GetNoLeak(const void* ptr) const {
  if (auto* enumerate = QueryAllocator< IAllocatorEnumerate >(
          mAllocators[mHeapTable.GetInline(ptr)], kIID_Enumerate)) {
    return enumerate->GetNoLeak(ptr);
  }
  return true;
}

IAllocatorEnumerate::SAllocInfo CGameAllocator::GetAllocInfo(const void* ptr) const {
  if (auto* enumerate = QueryAllocator< IAllocatorEnumerate >(
          mAllocators[mHeapTable.GetInline(ptr)], kIID_Enumerate)) {
    return enumerate->GetAllocInfo(ptr);
  }
  return SAllocInfo();
}

int CGameAllocator::EnumAllocations(FEnumCallback callback, const void* context, bool all) const {
  int result = 0;
  int heap = 0;
  for (IAllocator* allocator : mAllocators) {
    if (auto* enumerate = QueryAllocator< IAllocatorEnumerate >(allocator, kIID_Enumerate)) {
      const SHeapEnumeration enumeration = {callback, context, heap};
      ++heap;
      result += enumerate->EnumAllocations(SHeapEnumeration::Callback, &enumeration, all);
    }
  }
  return result;
}

void CGameAllocator::NamedEvent(const char* name) {
  for (IAllocator* allocator : mAllocators) {
    if (auto* statistics = QueryAllocator< IAllocatorStatistics >(allocator, kIID_Statistics)) {
      statistics->NamedEvent(name);
    }
  }
}

void CGameAllocator::DumpStatistics(FPrintCallback print, const void* context, uint flags) const {
  int heap = 0;
  for (IAllocator* allocator : mAllocators) {
    if (auto* statistics = QueryAllocator< IAllocatorStatistics >(allocator, kIID_Statistics)) {
      const SHeapPrint heapPrint = {print, context, heap};
      ++heap;
      statistics->DumpStatistics(SHeapPrint::Callback, &heapPrint, flags);
    }
  }
}

void CGameAllocator::FlushLogs() {
  for (IAllocator* allocator : mAllocators) {
    if (auto* statistics = QueryAllocator< IAllocatorStatistics >(allocator, kIID_Statistics)) {
      statistics->FlushLogs();
    }
  }
}

bool CGameAllocator::SetHeapTable(const void* ptr, size_t len, EHeap heap) {
  return mHeapTable.SetInline(ptr, len, heap);
}

void CGameAllocator::ClearHeapTable(const void* ptr, size_t len) {
  mHeapTable.SetInline(ptr, len, kHE_Invalid);
}

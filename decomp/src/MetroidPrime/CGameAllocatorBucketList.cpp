#include "MetroidPrime/CGameAllocatorBucketList.hpp"

#include "Kyoto/Alloc/CAllocatorLayerMappedGraphics.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Audio/CAllocatorLayerMappedAudioStacks.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "MetroidPrime/CGameAllocatorBucket.hpp"
#include "MetroidPrime/CGameBucketManager.hpp"
#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "rstl/algorithm.hpp"

extern "C" int vsnprintf(char* buf, size_t len, const char* format, __builtin_va_list args);

const uint CGameAllocatorBucketList::skAllBuckets = ~0u;

static const size_t skMegabyte = 1024 * 1024;

static inline const CGameAllocatorBucket* GetBucket(const IAllocator* allocator) {
  return static_cast< const CGameAllocatorBucket* >(allocator);
}

CGameAllocatorBucketList::CGameAllocatorBucketList(NGameMemoryManager::EMemoryType type, uint buckets,
                                                   size_t overflowSize, EHint overflowHint, IAllocator* owner)
: mStandard(nullptr)
, mOverflow(nullptr)
, mOverflowSize(overflowSize)
, mOverflowHint(overflowHint)
, mNumAllocations(0)
, mOwner(owner != nullptr ? owner : this) {
  const uint total = CGameGlobalObjects::GetGameBucketManager().GetTotalBucketCount(type);
  const uint count = rstl::min_val(buckets == skAllBuckets ? total : buckets, total);
  for (uint i = 0; i < count; ++i) {
    if (CGameAllocatorBucket* bucket = CGameGlobalObjects::GameBucketManager().AcquireBucket(type)) {
      CMemory::AddNestedAllocator(mOwner, bucket->GetMemory(), bucket->GetMemorySize());
      mStandard.PushBack(*bucket);
    }
  }
}

CGameAllocatorBucketList::~CGameAllocatorBucketList() {
  while (SAllocatorNode* node = mOverflow.PopFront()) {
    CGameAllocatorBucket* bucket = static_cast< CGameAllocatorBucket* >(node);
    CMemory::RemoveNestedAllocator(mOwner, bucket->GetMemory(), bucket->GetMemorySize());
    void* memory = bucket->GetMemory();
    delete bucket;
    CMemory::Free(memory);
  }
  while (SAllocatorNode* node = mStandard.PopFront()) {
    CGameAllocatorBucket* bucket = static_cast< CGameAllocatorBucket* >(node);
    CMemory::RemoveNestedAllocator(mOwner, bucket->GetMemory(), bucket->GetMemorySize());
    CGameGlobalObjects::GameBucketManager().ReleaseBucket(bucket);
  }
}

NGameMemoryManager::EMemoryType CGameAllocatorBucketList::GetMemoryType() const {
  const IAllocator* first = mStandard.GetAllocator(0);
  if (first == nullptr) {
    first = mOverflow.GetAllocator(0);
  }
  return first != nullptr ? GetBucket(first)->GetMemoryType() : NGameMemoryManager::kMT_Invalid;
}

uint CGameAllocatorBucketList::GetNumBuckets() const { return mOverflow.GetCount() + mStandard.GetCount(); }

uint CGameAllocatorBucketList::GetNumBucketsStandard() const { return mStandard.GetCount(); }

uint CGameAllocatorBucketList::GetNumBucketsOverflow() const { return mOverflow.GetCount(); }

bool CGameAllocatorBucketList::HasAllocations() const { return mNumAllocations != 0; }

static bool AddUsableSize(const IAllocator* allocator, void* context) {
  *static_cast< size_t* >(context) += GetBucket(allocator)->GetUsableSize();
  return true;
}

size_t CGameAllocatorBucketList::GetUsableSize() const {
  size_t size = 0;
  mStandard.RTraverse(AddUsableSize, &size);
  mOverflow.RTraverse(AddUsableSize, &size);
  return size;
}

static bool AddUsableSizeWithoutExtra(const IAllocator* allocator, void* context) {
  const CGameAllocatorBucket* bucket = GetBucket(allocator);
  const size_t size = bucket->GetUsableSize() > bucket->GetExtraSize() ? bucket->GetUsableSize() - bucket->GetExtraSize() : 0;
  *static_cast< size_t* >(context) += size;
  return true;
}

size_t CGameAllocatorBucketList::GetUsableSizeStandard() const {
  size_t size = 0;
  mStandard.RTraverse(AddUsableSizeWithoutExtra, &size);
  return size;
}

static bool AddUsableExtraSize(const IAllocator* allocator, void* context) {
  const CGameAllocatorBucket* bucket = GetBucket(allocator);
  *static_cast< size_t* >(context) += rstl::min_val(bucket->GetUsableSize(), bucket->GetExtraSize());
  return true;
}

size_t CGameAllocatorBucketList::GetUsableSizeOverflow() const {
  size_t size = 0;
  mStandard.RTraverse(AddUsableExtraSize, &size);
  mOverflow.RTraverse(AddUsableSize, &size);
  return size;
}

static bool AddMemorySize(const IAllocator* allocator, void* context) {
  *static_cast< size_t* >(context) += GetBucket(allocator)->GetMemorySize();
  return true;
}

size_t CGameAllocatorBucketList::GetMemorySize() const {
  size_t size = 0;
  mStandard.RTraverse(AddMemorySize, &size);
  mOverflow.RTraverse(AddMemorySize, &size);
  return size;
}

static bool AddMemorySizeWithoutExtra(const IAllocator* allocator, void* context) {
  const CGameAllocatorBucket* bucket = GetBucket(allocator);
  *static_cast< size_t* >(context) += bucket->GetMemorySize() - bucket->GetExtraSize();
  return true;
}

size_t CGameAllocatorBucketList::GetMemorySizeStandard() const {
  size_t size = 0;
  mStandard.RTraverse(AddMemorySizeWithoutExtra, &size);
  return size;
}

static bool AddExtraSize(const IAllocator* allocator, void* context) {
  *static_cast< size_t* >(context) += GetBucket(allocator)->GetExtraSize();
  return true;
}

size_t CGameAllocatorBucketList::GetMemorySizeOverflow() const {
  size_t size = 0;
  mStandard.RTraverse(AddExtraSize, &size);
  mOverflow.RTraverse(AddMemorySize, &size);
  return size;
}

bool CGameAllocatorBucketList::Initialize() {
  mOverflow.Initialize();
  return mStandard.Initialize();
}

void CGameAllocatorBucketList::Startup() {
  mOverflow.Startup();
  mStandard.Startup();
}

void CGameAllocatorBucketList::Shutdown() {
  mOverflow.Shutdown();
  mStandard.Shutdown();
}

void* CGameAllocatorBucketList::Alloc(size_t len, size_t align, EHint hint, EScope scope, SDebugInfo* info) {
  void* result = mStandard.Alloc(len, align, hint, scope, info);
  if (result == nullptr) {
    result = mOverflow.Alloc(len, align, hint, scope, info);
    if (result == nullptr) {
      AddOverflow(len, align);
      result = mOverflow.Alloc(len, align, hint, scope, info);
    }
  }
  if (result != nullptr) {
    ++mNumAllocations;
  }
  return result;
}

void CGameAllocatorBucketList::AddOverflow(size_t len, size_t align) {
  const IAllocator* first = mStandard.GetAllocator(0);
  CMemory::COverrideAllocationHintPusher hint(mOverflowHint);
  const size_t alignment = rstl::max_val(rstl::max_val(CAllocatorLayerMappedAudioStacks::GetAlignment(),
                                                       CAllocatorLayerMappedGraphics::GetAlignment()),
                                         skMegabyte);
  const size_t unit = rstl::max_val(rstl::max_val(CAllocatorLayerMappedAudioStacks::GetGranularity(),
                                                  CAllocatorLayerMappedGraphics::GetGranularity()),
                                    skMegabyte);
  const size_t size = (len + mOverflowSize + unit - 1) & ~(unit - 1);
  const NGameMemoryManager::EMemoryType type =
      first != nullptr ? GetBucket(first)->GetMemoryType() : NGameMemoryManager::kMT_Invalid;
  // the overflow of bucket 2 has the numbers 0x402, 0x802, ...
  const uint index = (first != nullptr ? GetBucket(first)->GetIndex() + 0x400 : 0x400) + mOverflow.GetCount() * 0x400;
  void* memory = CMemory::Alloc(size, EHint(2), EScope(1), rstl::max_val(alignment, align), "NA", "uint8");
  CGameAllocatorBucket* bucket =
      NEW CGameAllocatorBucket(memory, size, 0, type, index, CGameAllocatorStack::skDefaultDebugFlags);
  CMemory::AddNestedAllocator(mOwner, bucket->GetMemory(), bucket->GetMemorySize());
  mOverflow.PushBack(*bucket);
  bucket->Initialize();
  bucket->Startup();
}

bool CGameAllocatorBucketList::Free(void* ptr) {
  const bool freed = mStandard.Free(ptr) || mOverflow.Free(ptr);
  if (freed) {
    --mNumAllocations;
  }
  return freed;
}

bool CGameAllocatorBucketList::Contains(const void* ptr) const {
  return mOverflow.Contains(ptr) || mStandard.Contains(ptr);
}

size_t CGameAllocatorBucketList::GetSize(const void* ptr) const {
  const size_t size = mOverflow.GetSize(ptr);
  return size != 0 ? size : mStandard.GetSize(ptr);
}

IAllocator::SDebugInfo CGameAllocatorBucketList::GetDebugInfo(const void* ptr) const {
  if (mOverflow.Contains(ptr)) {
    return mOverflow.GetDebugInfo(ptr);
  }
  return mStandard.GetDebugInfo(ptr);
}

void* CGameAllocatorBucketList::Resize(const void* ptr, size_t len, EPosition position) {
  void* result = mOverflow.Resize(ptr, len, position);
  return result != nullptr ? result : mStandard.Resize(ptr, len, position);
}

bool CGameAllocatorBucketList::ReleaseAll() {
  mNumAllocations = 0;
  const bool overflow = mOverflow.ReleaseAll();
  const bool standard = mStandard.ReleaseAll();
  return overflow && standard;
}

bool CGameAllocatorBucketList::QueryInterface(EInterfaceId id, void** out) {
  switch (id) {
  case kIID_MappedMemory:
    *out = static_cast< IAllocatorMappedMemory* >(this);
    return true;
  case kIID_HeapMetrics:
    *out = static_cast< IAllocatorHeapMetrics* >(this);
    return true;
  case kIID_Context:
    *out = static_cast< IAllocatorContext* >(this);
    return true;
  case kIID_Enumerate:
    *out = static_cast< IAllocatorEnumerate* >(this);
    return true;
  case kIID_Statistics:
    *out = static_cast< IAllocatorStatistics* >(this);
    return true;
  default:
    return false;
  }
}

void CGameAllocatorBucketList::Think(float dt) {
  mOverflow.Think(dt);
  mStandard.Think(dt);
}

IMappedMemory* CGameAllocatorBucketList::AllocMappedMemory(size_t len, size_t align, EHint hint,
                                                           IMappedMemory::EType type, SDebugInfo* info) {
  IMappedMemory* result = mStandard.AllocMappedMemory(len, align, hint, type, info);
  if (result == nullptr) {
    result = mOverflow.AllocMappedMemory(len, align, hint, type, info);
    if (result == nullptr) {
      AddOverflow(len, align);
      result = mOverflow.AllocMappedMemory(len, align, hint, type, info);
    }
  }
  if (result != nullptr) {
    ++mNumAllocations;
  }
  return result;
}

bool CGameAllocatorBucketList::FreeMappedMemory(IMappedMemory* memory) {
  const bool freed = mStandard.FreeMappedMemory(memory) || mOverflow.FreeMappedMemory(memory);
  if (freed) {
    --mNumAllocations;
  }
  return freed;
}

bool CGameAllocatorBucketList::ContainsMappedMemory(const IMappedMemory* memory) const {
  return mOverflow.ContainsMappedMemory(memory) || mStandard.ContainsMappedMemory(memory);
}

IAllocator::SDebugInfo CGameAllocatorBucketList::GetDebugInfoMappedMemory(const IMappedMemory* memory) const {
  if (mOverflow.ContainsMappedMemory(memory)) {
    return mOverflow.GetDebugInfoMappedMemory(memory);
  }
  return mStandard.GetDebugInfoMappedMemory(memory);
}

int CGameAllocatorBucketList::GetNumHeaps() const { return mOverflow.GetCount() + mStandard.GetCount(); }

char* CGameAllocatorBucketList::GetHeapName(int heap, void* buf, size_t len) const {
  char* name = static_cast< char* >(buf);
  const int count = mOverflow.GetCount() + mStandard.GetCount();
  const char* list = "unk";
  size_t size = 0;
  const char* type = "MemoryType";
  int index = -1;
  if (heap >= 0 && heap < count) {
    if (const IAllocator* standard = mStandard.GetAllocator(heap)) {
      const CGameAllocatorBucket* bucket = GetBucket(standard);
      size = bucket->GetMemorySize();
      type = CGameBucketManager::GetMemoryTypeString(bucket->GetMemoryType());
      index = bucket->GetIndex();
      list = "std";
    } else if (const IAllocator* overflow = mOverflow.GetAllocator(heap - mStandard.GetCount())) {
      const CGameAllocatorBucket* bucket = GetBucket(overflow);
      size = bucket->GetMemorySize();
      type = CGameBucketManager::GetMemoryTypeString(bucket->GetMemoryType());
      index = bucket->GetIndex();
      list = "ovr";
    }
  }
  CBasics::StringizeToBuffer(name, uint(len), "%02d%s_%zumb_%s%02d", heap, list, (size + 0xfffff) >> 20, type, index);
  return name;
}

IAllocatorHeapMetrics::SHeapMetrics CGameAllocatorBucketList::GetHeapMetrics(int heap, EHeapMetricsFlags flags) const {
  const int overflow = heap - mStandard.GetCount();
  return overflow >= 0 ? mOverflow.GetHeapMetrics(overflow, flags) : mStandard.GetHeapMetrics(heap, flags);
}

int CGameAllocatorBucketList::GetHeapIndex(const void* ptr) const {
  const int overflow = mOverflow.GetHeapIndex(ptr);
  return overflow != -1 ? overflow + mStandard.GetCount() : mStandard.GetHeapIndex(ptr);
}

uint CGameAllocatorBucketList::GetCategoryCount(ECategory category) const {
  const uint overflow = mOverflow.GetCategoryCount(category);
  return mStandard.GetCategoryCount(category) + overflow;
}

size_t CGameAllocatorBucketList::GetCategorySize(ECategory category) const {
  const size_t overflow = mOverflow.GetCategorySize(category);
  return mStandard.GetCategorySize(category) + overflow;
}

uint CGameAllocatorBucketList::GetHeapCategoryCount(int heap, ECategory category) const {
  const int overflow = heap - mStandard.GetCount();
  return overflow >= 0 ? mOverflow.GetHeapCategoryCount(overflow, category)
                       : mStandard.GetHeapCategoryCount(heap, category);
}

size_t CGameAllocatorBucketList::GetHeapCategorySize(int heap, ECategory category) const {
  const int overflow = heap - mStandard.GetCount();
  return overflow >= 0 ? mOverflow.GetHeapCategorySize(overflow, category)
                       : mStandard.GetHeapCategorySize(heap, category);
}

void CGameAllocatorBucketList::SetNoLeak(const void* ptr) const {
  mOverflow.SetNoLeak(ptr);
  mStandard.SetNoLeak(ptr);
}

void CGameAllocatorBucketList::ClrNoLeak(const void* ptr) const {
  mOverflow.ClrNoLeak(ptr);
  mStandard.ClrNoLeak(ptr);
}

bool CGameAllocatorBucketList::GetNoLeak(const void* ptr) const {
  return mOverflow.GetNoLeak(ptr) || mStandard.GetNoLeak(ptr);
}

IAllocatorEnumerate::SAllocInfo CGameAllocatorBucketList::GetAllocInfo(const void* ptr) const {
  if (mOverflow.Contains(ptr)) {
    return mOverflow.GetAllocInfo(ptr);
  }
  return mStandard.GetAllocInfo(ptr);
}

// The overflow's heaps come after the standard ones.
struct SEnumOverflow {
  IAllocatorEnumerate::FEnumCallback mCallback;
  const void* mContext;
  int mFirstHeap;
};

static bool EnumOverflow(int heap, const IAllocatorEnumerate::SAllocInfo& info, const void* context) {
  const SEnumOverflow& to = *static_cast< const SEnumOverflow* >(context);
  return to.mCallback(to.mFirstHeap + heap, info, to.mContext);
}

int CGameAllocatorBucketList::EnumAllocations(FEnumCallback callback, const void* context, bool all) const {
  const int standard = mStandard.EnumAllocations(callback, context, all);
  const SEnumOverflow overflow = {callback, context, mStandard.GetCount()};
  return mOverflow.EnumAllocations(EnumOverflow, &overflow, all) + standard;
}

void CGameAllocatorBucketList::NamedEvent(const char* name) {
  mOverflow.NamedEvent(name);
  mStandard.NamedEvent(name);
}

struct SPrintOverflow {
  IAllocatorStatistics::FPrintCallback mPrint;
  const void* mContext;
  int mFirstHeap;
};

static void PrintOverflow(int heap, IAllocatorStatistics::EFlag flag, const void* context, const char* format, ...) {
  const SPrintOverflow& to = *static_cast< const SPrintOverflow* >(context);
  char text[1024];
  __builtin_va_list args;
  __builtin_va_start(args, format);
  vsnprintf(text, sizeof(text), format, args);
  __builtin_va_end(args);
  to.mPrint(to.mFirstHeap + heap, flag, to.mContext, "%s", text);
}

void CGameAllocatorBucketList::DumpStatistics(FPrintCallback print, const void* context, uint flags) const {
  mStandard.DumpStatistics(print, context, flags);
  const SPrintOverflow overflow = {print, context, mStandard.GetCount()};
  mOverflow.DumpStatistics(PrintOverflow, &overflow, flags);
}

void CGameAllocatorBucketList::FlushLogs() {
  mOverflow.FlushLogs();
  mStandard.FlushLogs();
}

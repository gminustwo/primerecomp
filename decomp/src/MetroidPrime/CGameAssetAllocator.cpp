#include "MetroidPrime/CGameAssetAllocator.hpp"

#include "Kyoto/Alloc/CGameAllocatorStack.hpp"
#include "Kyoto/Alloc/CMemorySys.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "MetroidPrime/CGameBucketManager.hpp"

const uint CGameAssetAllocator::skAllBuckets = CGameAllocatorBucketList::skAllBuckets;
const CGameAssetAllocator::CDebugFlags CGameAssetAllocator::skDefaultDebugFlags(5);

inline CGameAssetAllocator::CDebugFlags CGameAssetAllocator::GetFlags(CDebugFlags flags) {
  switch (CMemorySys::GetDebugLayers()) {
  case CMemorySys::kDL_None:
    return CDebugFlags();
  case CMemorySys::kDL_Some:
    return skDefaultDebugFlags;
  case CMemorySys::kDL_All:
    return CDebugFlags(-1);
  default:
    return flags;
  }
}

CGameAssetAllocator::CGameAssetAllocator(NGameMemoryManager::EMemoryType type, uint buckets, CDebugFlags flags,
                                         const char*)
: mDebugFlags(GetFlags(flags)), mBuckets(type, buckets, 4 * 1024 * 1024, EHint(0x100), this) {
  CAllocatorLayer* lock = &mLock;
  mAllocator = lock->Link(&mBuckets, CAllocatorLayer::kLOLA_No);
}

CGameAssetAllocator::~CGameAssetAllocator() {
  CAllocatorLayer* layer = static_cast< CAllocatorLayer* >(mAllocator);
  IAllocator* below = layer->GetLinked();
  layer->Link(nullptr, CAllocatorLayer::kLOLA_No);
  mAllocator = below;
}

bool CGameAssetAllocator::Initialize() { return mAllocator->Initialize(); }

void CGameAssetAllocator::Startup() { mAllocator->Startup(); }

void CGameAssetAllocator::Shutdown() { mAllocator->Shutdown(); }

void* CGameAssetAllocator::Alloc(size_t len, size_t align, EHint hint, EScope scope, SDebugInfo* info) {
  return mAllocator->Alloc(len, align, hint, scope, info);
}

bool CGameAssetAllocator::Free(void* ptr) { return mAllocator->Free(ptr); }

bool CGameAssetAllocator::Contains(const void* ptr) const { return mAllocator->Contains(ptr); }

size_t CGameAssetAllocator::GetSize(const void* ptr) const { return mAllocator->GetSize(ptr); }

IAllocator::SDebugInfo CGameAssetAllocator::GetDebugInfo(const void* ptr) const {
  return mAllocator->GetDebugInfo(ptr);
}

void* CGameAssetAllocator::Resize(const void* ptr, size_t len, EPosition position) {
  return mAllocator->Resize(ptr, len, position);
}

bool CGameAssetAllocator::ReleaseAll() { return mAllocator->ReleaseAll(); }

bool CGameAssetAllocator::QueryInterface(EInterfaceId id, void** out) {
  if (id == kIID_HeapMetrics) {
    *out = static_cast< IAllocatorHeapMetrics* >(this);
    return true;
  }
  return mAllocator->QueryInterface(id, out);
}

void CGameAssetAllocator::Think(float dt) { mAllocator->Think(dt); }

static inline IAllocatorHeapMetrics* GetMetrics(IAllocator* allocator) {
  void* metrics = nullptr;
  const bool has = allocator->QueryInterface(IAllocator::kIID_HeapMetrics, &metrics);
  return metrics != nullptr && has ? static_cast< IAllocatorHeapMetrics* >(metrics) : nullptr;
}

int CGameAssetAllocator::GetNumHeaps() const {
  const IAllocatorHeapMetrics* metrics = GetMetrics(mAllocator);
  return metrics != nullptr ? metrics->GetNumHeaps() : 1;
}

char* CGameAssetAllocator::GetHeapName(int heap, void* buf, size_t len) const {
  char* name = static_cast< char* >(buf);
  if (len != 0) {
    *name = '\0';
  }
  if (const IAllocatorHeapMetrics* metrics = GetMetrics(mAllocator)) {
    metrics->GetHeapName(heap, buf, len);
  } else {
    const size_t size = mBuckets.GetMemorySize();
    const char* type = CGameBucketManager::GetMemoryTypeString(mBuckets.GetMemoryType());
    CBasics::StringizeToBuffer(name, uint(len), "%zumb_%s", (size + 0xfffff) >> 20, type);
  }
  return name;
}

IAllocatorHeapMetrics::SHeapMetrics CGameAssetAllocator::GetHeapMetrics(int heap, EHeapMetricsFlags flags) const {
  if (const IAllocatorHeapMetrics* metrics = GetMetrics(mAllocator)) {
    return metrics->GetHeapMetrics(heap, flags);
  }
  return SHeapMetrics();
}

int CGameAssetAllocator::GetHeapIndex(const void* ptr) const {
  const IAllocatorHeapMetrics* metrics = GetMetrics(mAllocator);
  return metrics != nullptr ? metrics->GetHeapIndex(ptr) : 0;
}

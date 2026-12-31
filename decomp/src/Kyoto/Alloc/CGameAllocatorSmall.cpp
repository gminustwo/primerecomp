#include "Kyoto/Alloc/CGameAllocatorSmall.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "rstl/new.hpp"

enum { kDebugHint = IAllocator::kHI_Aligned | IAllocator::kHI_Internal | IAllocator::kHI_MayFail };

static inline void* AllocDebug(IAllocator* allocator, size_t len, int hint, const char* type) {
  IAllocator::SDebugInfo info(len, 8, "NA", type, IAllocator::kCA_Debug);
  return allocator->Alloc(len, 8, IAllocator::EHint(hint), IAllocator::kSC_Default, &info);
}

CGameAllocatorSmall::CDebugData::CDebugData(CDebugData* next, void* ptr, size_t len,
                                                   uint numSheets, IAllocator* allocator)
: mNext(next), mStart(static_cast< uchar* >(ptr)), mEnd(mStart + len) {
  if (allocator != nullptr) {
    const size_t sheetsLen = numSheets * sizeof(SSheet);
    mSheets = static_cast< SSheet* >(AllocDebug(
        allocator, sheetsLen, kDebugHint | IAllocator::kHI_TopOfHeap, "CDebugData::SSheet"));
    mNumSheets = numSheets;
    if (mSheets != nullptr) {
      CBasics::FastZeroMemory(mSheets, sheetsLen);
    }
  } else {
    mSheets = nullptr;
    mNumSheets = numSheets;
  }
}

CGameAllocatorSmall::CDebugData*
CGameAllocatorSmall::CDebugData::New(CDebugData* list, void* ptr, size_t len, uint numSheets,
                                     IAllocator* allocator) {
  if (allocator != nullptr) {
    if (void* memory = AllocDebug(allocator, sizeof(CDebugData),
                                  kDebugHint | IAllocator::kHI_TopOfHeap, "CDebugData")) {
      return ::new (memory) CDebugData(list, ptr, len, numSheets, allocator);
    }
  }
  return list;
}

CGameAllocatorSmall::CDebugData*
CGameAllocatorSmall::CDebugData::Delete(CDebugData* list, void* ptr, size_t,
                                        IAllocator* allocator) {
  CDebugData* prev = nullptr;
  for (CDebugData* data = list; data != nullptr; prev = data, data = data->mNext) {
    if (data->mStart <= ptr && data->mEnd > ptr) {
      CDebugData* next = data->mNext;
      if (data->mSheets != nullptr) {
        for (size_t i = 0; i < data->mNumSheets; ++i) {
          for (SBlock& block : data->mSheets[i].mBlocks) {
            block.Free(allocator);
          }
        }
        if (allocator != nullptr) {
          allocator->Free(data->mSheets);
        }
      }
      if (allocator != nullptr) {
        allocator->Free(data);
      }
      if (prev != nullptr) {
        prev->mNext = next;
        return list;
      }
      return next;
    }
  }
  return list;
}

CGameAllocatorSmall::CDebugData* CGameAllocatorSmall::CDebugData::Find(CDebugData* list,
                                                                       const void* ptr) {
  for (CDebugData* data = list; data != nullptr; data = data->mNext) {
    if (data->mStart <= ptr && data->mEnd > ptr && data->mSheets != nullptr) {
      return data;
    }
  }
  return nullptr;
}

void CGameAllocatorSmall::CDebugData::SetDebugInfo(uint sheet, uint block, uint alloc,
                                                   uint numAllocs, const SDebugInfo* info,
                                                   IAllocator* allocator) {
  SBlock& data = mSheets[sheet].mBlocks[block];
  if (data.mNumInfos != numAllocs) {
    data.Free(allocator);
    if (allocator != nullptr) {
      const size_t len = numAllocs * sizeof(SDebugInfo);
      if (void* infos = AllocDebug(allocator, len, kDebugHint, "IAllocator::SDebugInfo")) {
        CBasics::FastZeroMemory(infos, len);
        data.mInfos = static_cast< SDebugInfo* >(infos);
        data.mNumInfos = numAllocs;
      }
    }
  }
  if (data.mInfos != nullptr) {
    data.mInfos[alloc] = *info;
  }
}

IAllocator::SDebugInfo CGameAllocatorSmall::CDebugData::GetDebugInfo(uint sheet, uint block,
                                                                     uint alloc) const {
  const SBlock& data = mSheets[sheet].mBlocks[block];
  if (data.mInfos != nullptr) {
    return data.mInfos[alloc];
  }
  return SDebugInfo();
}

CGameAllocatorSmall::CGameAllocatorSmall(const void* begin, const void* end, const char* name,
                                         IAllocator* debugAllocator)
: mName(name != nullptr ? name : "CGameAllocatorSmall")
, mDebugAllocator(debugAllocator)
, mAllocator(begin, end)
, mDebugData(nullptr) {}

CGameAllocatorSmall::~CGameAllocatorSmall() {}

size_t CGameAllocatorSmall::GetLargestPossibleSize() { return 0x1000; }

size_t CGameAllocatorSmall::GetLargestPossibleAlignment() { return 0x1000; }

bool CGameAllocatorSmall::Initialize() {
  mInitialized = true;
  return true;
}

void CGameAllocatorSmall::Startup() {}

void CGameAllocatorSmall::Shutdown() {
  if (mAllocator.HasExpansions()) {
    CMemory::PrintAllocations(this, CMemory::kOF_ShutdownCheck);
  }
  mInitialized = false;
}

void* CGameAllocatorSmall::Alloc(size_t len, size_t align, EHint, EScope, SDebugInfo*) {
  return mAllocator.Alloc(len, align);
}

bool CGameAllocatorSmall::Free(void* ptr) { return mAllocator.Free(ptr); }

bool CGameAllocatorSmall::Contains(const void* ptr) const { return mAllocator.Contains(ptr); }

size_t CGameAllocatorSmall::GetSize(const void* ptr) const { return mAllocator.GetSize(ptr); }

IAllocator::SDebugInfo CGameAllocatorSmall::GetDebugInfo(const void*) const { return SDebugInfo(); }

bool CGameAllocatorSmall::ReleaseAll() { return false; }

bool CGameAllocatorSmall::QueryInterface(EInterfaceId id, void** out) {
  switch (id) {
  case kIID_Enumerate:
    *out = static_cast< IAllocatorEnumerate* >(this);
    return true;
  case kIID_Expandable:
    *out = static_cast< IAllocatorExpandable* >(this);
    return true;
  case kIID_HeapMetrics:
    *out = static_cast< IAllocatorHeapMetrics* >(this);
    return true;
  case kIID_Statistics:
    *out = static_cast< IAllocatorStatistics* >(this);
    return true;
  default:
    *out = nullptr;
    return false;
  }
}

bool CGameAllocatorSmall::Expand(void* ptr, size_t len) { return mAllocator.Expand(ptr, len) != 0; }

void* CGameAllocatorSmall::Contract(size_t* len) { return mAllocator.Contract(len); }

bool CGameAllocatorSmall::HasExpansions() const { return mAllocator.HasExpansions(); }

int CGameAllocatorSmall::GetNumHeaps() const { return 1; }

char* CGameAllocatorSmall::GetHeapName(int heap, void* buf, size_t len) const {
  char* text = static_cast< char* >(buf);
  CBasics::StringizeToBuffer(text, static_cast< uint >(len), "%s", heap < 0 ? "Invalid" : mName);
  return text;
}

IAllocatorHeapMetrics::SHeapMetrics
CGameAllocatorSmall::GetHeapMetrics(int heap, EHeapMetricsFlags flags) const {
  SHeapMetrics result = mMetrics;
  if (heap >= 0) {
    const uint curAllocs = mAllocator.GetNumAllocs();
    const size_t size = mAllocator.GetMemorySize();
    const size_t usable = mAllocator.GetUsableSize();
    result.mHeapSize = size;
    result.mCurAllocs = curAllocs;
    result.mUsed = size - usable;
    result.mFree = usable;
    if (flags & kHMF_LargestFree) {
      result.mLargestFree = mAllocator.GetLargestAvailableSize();
    }
    if (flags & kHMF_ResetRecentPeak) {
      mMetrics.mRecentPeakUsed = 0;
    }
    if (flags & kHMF_ResetPeak) {
      mMetrics.mPeakUsed = 0;
    }
    if (mMetrics.mNumAllocs != 0) {
      result.mAverageAlloc = mMetrics.mUsed / mMetrics.mNumAllocs;
    }
    mMetrics.mRecentAllocs = 0;
  }
  return result;
}

int CGameAllocatorSmall::GetHeapIndex(const void* ptr) const {
  return ptr != nullptr && mAllocator.Contains(ptr) ? 0 : -1;
}

void CGameAllocatorSmall::SetNoLeak(const void*) const {}

void CGameAllocatorSmall::ClrNoLeak(const void*) const {}

bool CGameAllocatorSmall::GetNoLeak(const void*) const { return false; }

IAllocatorEnumerate::SAllocInfo CGameAllocatorSmall::GetAllocInfo(const void* ptr) const {
  const CSmallBlockAllocator::SAllocInfo info = mAllocator.GetAllocInfo(ptr);
  SAllocInfo result;
  result.mPtr = info.mPtr;
  result.mSize = info.mSize;
  result.mFlags = info.mFlags & CSmallBlockAllocator::SAllocInfo::kAIF_Allocated;
  return result;
}

int CGameAllocatorSmall::EnumAllocations(FEnumCallback callback, const void* context,
                                         bool all) const {
  SEnumContext enumContext = {callback, context, all, 0, mDebugData};
  return mAllocator.Enumerate(EnumCallback, &enumContext);
}

uint CGameAllocatorSmall::EnumCallback(const CSmallBlockAllocator::SBlockInfo&,
                                       const CSmallBlockAllocator::SAllocInfo& alloc,
                                       void* context) {
  const SEnumContext* self = static_cast< const SEnumContext* >(context);
  const bool internal = alloc.mFlags & CSmallBlockAllocator::SAllocInfo::kAIF_Internal;
  if (!self->mAll && internal) {
    return 0;
  }
  SDebugInfo debugInfo;
  SAllocInfo info;
  info.mPtr = alloc.mPtr;
  info.mSize = alloc.mSize;
  info.mFlags = alloc.mFlags & CSmallBlockAllocator::SAllocInfo::kAIF_Allocated;
  if (internal) {
    debugInfo.mType = "internal_memory_data";
    debugInfo.mCategory = kCA_Expansion;
    info.mFlags |= SAllocInfo::kAIF_Internal;
    info.mDebugInfo = &debugInfo;
  }
  self->mCallback(self->mHeap, info, self->mContext);
  return 1;
}

void CGameAllocatorSmall::NamedEvent(const char*) {}

void CGameAllocatorSmall::DumpStatistics(FPrintCallback print, const void* context, uint) const {
  print(0, kSF_None, context, "Statistics for %s heap\r\n", mName);
}

void CGameAllocatorSmall::FlushLogs() {}

void CGameAllocatorSmall::UpdateMetricsAlloc(const void* ptr) {
  const size_t len = mAllocator.GetSize(ptr);
  const uint curAllocs = mAllocator.GetNumAllocs();
  ++mMetrics.mNumAllocs;
  mMetrics.mUsed += len;
  if (curAllocs > mMetrics.mPeakAllocs) {
    mMetrics.mPeakAllocs = curAllocs;
  }
  if (mMetrics.mUsed > mMetrics.mPeakUsed) {
    mMetrics.mPeakUsed = mMetrics.mUsed;
  }
  if (mMetrics.mUsed > mMetrics.mRecentPeakUsed) {
    mMetrics.mRecentPeakUsed = mMetrics.mUsed;
  }
  if (len < mMetrics.mSmallestAlloc) {
    mMetrics.mSmallestAlloc = len;
  }
  if (len > mMetrics.mLargestAlloc) {
    mMetrics.mLargestAlloc = len;
  }
  ++mMetrics.mRecentAllocs;
}

void CGameAllocatorSmall::UpdateMetricsFree(const void* ptr) {
  mMetrics.mUsed -= mAllocator.GetSize(ptr);
}

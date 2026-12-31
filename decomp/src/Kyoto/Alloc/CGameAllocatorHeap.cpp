#include "Kyoto/Alloc/CGameAllocatorHeap.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "rstl/new.hpp"

enum : size_t {
  kGranularity = 0x20, // blocks begin where their memory is aligned to this
  kBinShift = 19,      // the last list has everything from here on
};

static inline size_t Address(const void* ptr) { return reinterpret_cast< size_t >(ptr); }

// A block's size with its header, in whole granules.
static inline size_t GetBlockSize(size_t len) {
  return (static_cast< uint >(len) + CGameAllocatorHeap::kHeaderSize + uint(kGranularity) - 1) &
         ~(uint(kGranularity) - 1);
}

CGameAllocatorHeap::CGameAllocatorHeap(const char* name)
: mName(name != nullptr ? name : "CGameAllocatorHeap")
, mStart(nullptr)
, mEnd(nullptr)
, mFirst(nullptr)
, mLast(nullptr)
, mBins() {}

CGameAllocatorHeap::~CGameAllocatorHeap() {}

bool CGameAllocatorHeap::Initialize() {
  mInitialized = true;
  return true;
}

void CGameAllocatorHeap::Startup() {}

void CGameAllocatorHeap::Shutdown() {
  if (mMetrics.mCurAllocs != 0) {
    CMemory::PrintAllocations(this, CMemory::kOF_ShutdownCheck);
  }
  mInitialized = false;
}

bool CGameAllocatorHeap::HasAllocations() const { return mMetrics.mCurAllocs != 0; }

void* CGameAllocatorHeap::Alloc(size_t len, size_t align, EHint hint, EScope, SDebugInfo*) {
  const bool aligned = (hint & kHI_Aligned) && align > kGranularity;
  if (aligned) {
    len += align - kHeaderSize;
  }
  SGameMemInfo* info = FindFreeBlockByHint(len, hint);
  if (info == nullptr) {
    return nullptr;
  }
  UpdateAllocDebugStats(len, info->GetLength() + kHeaderSize);
  void* memory = info->GetMemory();
  if (aligned && (Address(memory) & (align - 1)) != 0) {
    void* alignedMemory =
        reinterpret_cast< void* >((Address(memory) + align - 1 + kHeaderSize) & -align);
    SGameMemInfo* second = SGameMemInfo::FromMemory(alignedMemory);
    const SGameMemInfo copy = *info;
    second->mPrev = (copy.mPrev & (SGameMemInfo::kGMI_Allocated | SGameMemInfo::kGMI_End)) |
                    Address(memory) | SGameMemInfo::kGMI_Aligned;
    second->mNext = copy.mNext;
    second->mPrevFree = copy.mPrevFree;
    second->mNextFree = copy.mNextFree;
    return alignedMemory;
  }
  return memory;
}

CGameAllocatorHeap::SGameMemInfo* CGameAllocatorHeap::FindFreeBlockByHint(size_t len,
                                                                                 EHint hint) {
  SGameMemInfo* (CGameAllocatorHeap::*find)(size_t) =
      (hint & kHI_TopOfHeap) ? &CGameAllocatorHeap::FindFreeBlockFromTopOfHeap
                             : &CGameAllocatorHeap::FindFreeBlock;
  return (this->*find)(len);
}

void CGameAllocatorHeap::UpdateAllocDebugStats(size_t len, size_t blockLen) {
  const uint before = mMetrics.mNumAllocs;
  ++mMetrics.mRecentAllocs;
  ++mMetrics.mCurAllocs;
  ++mMetrics.mNumAllocs;
  mMetrics.mUsed += blockLen;
  mMetrics.mFree -= blockLen;
  if (mMetrics.mCurAllocs > mMetrics.mPeakAllocs) {
    mMetrics.mPeakAllocs = mMetrics.mCurAllocs;
  }
  if (mMetrics.mUsed > mMetrics.mPeakUsed) {
    mMetrics.mPeakUsed = mMetrics.mUsed;
  }
  if (mMetrics.mUsed > mMetrics.mRecentPeakUsed) {
    mMetrics.mRecentPeakUsed = mMetrics.mUsed;
  }
  if (mMetrics.mSmallestAlloc > len) { // never: it begins at 0
    mMetrics.mSmallestAlloc = len;
  }
  if (mMetrics.mLargestAlloc < len) {
    mMetrics.mLargestAlloc = len;
  }
  mMetrics.mAverageAlloc = (mMetrics.mAverageAlloc * before + len) / mMetrics.mNumAllocs;
}

bool CGameAllocatorHeap::Free(void* ptr) {
  if (ptr != nullptr) {
    FreeNormalAllocation(ptr);
  }
  return true;
}

size_t CGameAllocatorHeap::FreeNormalAllocation(const void* ptr) {
  SGameMemInfo* info = SGameMemInfo::FromMemory(ptr);
  while (info->IsAligned()) {
    info = SGameMemInfo::FromMemory(info->GetPrev());
  }
  const size_t blockLen = info->GetLength() + kHeaderSize;
  SGameMemInfo* next = info->mNext;
  SGameMemInfo* prev = info->GetPrev();
  if (prev != nullptr && !prev->IsAllocated()) {
    RemoveEntryFromFreeList(prev);
    prev->mNext = next;
    if (next != nullptr) {
      next->SetPrev(prev);
    }
    info = prev;
  }
  if (next != nullptr && !next->IsAllocated()) {
    RemoveEntryFromFreeList(next);
    info->mNext = next->mNext;
    if (info->mNext != nullptr) {
      info->mNext->SetPrev(info);
    }
  }
  AddEntryToFreeList(info);
  --mMetrics.mCurAllocs;
  mMetrics.mUsed -= blockLen;
  mMetrics.mFree += blockLen;
  return blockLen;
}

bool CGameAllocatorHeap::Contains(const void* ptr) const { return mStart <= ptr && mEnd > ptr; }

size_t CGameAllocatorHeap::GetSize(const void* ptr) const { return GetSizeNormalAllocation(ptr); }

size_t CGameAllocatorHeap::GetSizeNormalAllocation(const void* ptr) const {
  return SGameMemInfo::FromMemory(ptr)->GetLength();
}

IAllocator::SDebugInfo CGameAllocatorHeap::GetDebugInfo(const void*) const { return SDebugInfo(); }

bool CGameAllocatorHeap::ReleaseAll() {
  SGameMemInfo* info = mFirst;
  while (info != nullptr) {
    SGameMemInfo* next = info->mNext;
    if (info->IsAllocated() && !info->IsEnd()) {
      FreeNormalAllocation(info->GetMemory());
    }
    info = next;
  }
  return true;
}

bool CGameAllocatorHeap::QueryInterface(EInterfaceId id, void** out) {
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

bool CGameAllocatorHeap::Expand(void* ptr, size_t len) {
  if (mStart != nullptr) {
    return false;
  }
  mStart = static_cast< uchar* >(ptr);
  mEnd = mStart + len;
  const size_t first =
      ((Address(ptr) + kHeaderSize + kGranularity - 1) & ~(kGranularity - 1)) - kHeaderSize;
  const size_t last = (Address(mEnd) - sizeof(SGameMemInfo)) & ~size_t(7);
  const size_t end = last + sizeof(SGameMemInfo);
  if (first <= end) {
    const size_t size = end - first;
    if (size >= 2 * sizeof(SGameMemInfo)) {
      mFirst = new (reinterpret_cast< void* >(first))
          SGameMemInfo(SGameMemInfo::kGMI_Allocated, nullptr);
      mLast = new (reinterpret_cast< void* >(last))
          SGameMemInfo(SGameMemInfo::kGMI_Allocated | SGameMemInfo::kGMI_End, nullptr);
      mFirst->mNext = mLast;
      mLast->SetPrev(mFirst);
      AddEntryToFreeList(mFirst);
    }
    mMetrics.mHeapSize = size;
    mMetrics.mFree = size;
  }
  return true;
}

void CGameAllocatorHeap::AddEntryToFreeList(SGameMemInfo* info) {
  LinkToFreeList(GetFreeBinEntryForSize(info->GetLength()), info);
}

void* CGameAllocatorHeap::Contract(size_t* len) {
  uchar* start = mStart;
  if (start == nullptr || mMetrics.mCurAllocs != 0) {
    return nullptr;
  }
  if (len != nullptr) {
    *len = mEnd - start;
  }
  mStart = nullptr;
  mEnd = nullptr;
  mFirst = nullptr;
  mLast = nullptr;
  CBasics::FastZeroMemory(mBins, sizeof(mBins));
  return start;
}

bool CGameAllocatorHeap::HasExpansions() const { return mStart != nullptr; }

int CGameAllocatorHeap::GetNumHeaps() const { return 1; }

char* CGameAllocatorHeap::GetHeapName(int heap, void* buf, size_t len) const {
  char* text = static_cast< char* >(buf);
  CBasics::StringizeToBuffer(text, static_cast< uint >(len), "%s", heap < 0 ? "Invalid" : mName);
  return text;
}

IAllocatorHeapMetrics::SHeapMetrics
CGameAllocatorHeap::GetHeapMetrics(int heap, EHeapMetricsFlags flags) const {
  SHeapMetrics result;
  if (heap >= 0) {
    result = mMetrics;
    if (flags & kHMF_ResetRecentPeak) {
      mMetrics.mRecentPeakUsed = mMetrics.mUsed;
    }
    if (flags & kHMF_ResetPeak) {
      mMetrics.mPeakUsed = mMetrics.mUsed;
    }
    mMetrics.mRecentAllocs = 0;
    if (flags & kHMF_LargestFree) {
      result.mLargestFree = GetLargestAvailableSize();
    }
  }
  return result;
}

size_t CGameAllocatorHeap::GetLargestAvailableSize() const {
  size_t largest = 0;
  for (const SGameMemInfo* info = mFirst; info != nullptr; info = info->mNext) {
    const size_t len = info->GetLength();
    if (!info->IsAllocated() && len > largest) {
      largest = len;
    }
  }
  return largest;
}

int CGameAllocatorHeap::GetHeapIndex(const void* ptr) const {
  return ptr != nullptr && mStart <= ptr && mEnd > ptr ? 0 : -1;
}

void CGameAllocatorHeap::SetNoLeak(const void*) const {}

void CGameAllocatorHeap::ClrNoLeak(const void*) const {}

bool CGameAllocatorHeap::GetNoLeak(const void*) const { return false; }

static inline IAllocatorEnumerate::SAllocInfo
DescribeBlock(const CGameAllocatorHeap::SGameMemInfo* info) {
  if (info->IsAligned()) {
    info = CGameAllocatorHeap::SGameMemInfo::FromMemory(info->GetPrev());
  }
  IAllocatorEnumerate::SAllocInfo result;
  result.mPtr = info;
  result.mSize = info->GetLength() + CGameAllocatorHeap::kHeaderSize;
  result.mFlags = info->IsAllocated();
  return result;
}

IAllocatorEnumerate::SAllocInfo CGameAllocatorHeap::GetAllocInfo(const void* ptr) const {
  return DescribeBlock(SGameMemInfo::FromMemory(ptr));
}

int CGameAllocatorHeap::EnumAllocations(FEnumCallback callback, const void* context, bool) const {
  int count = 0;
  for (const SGameMemInfo* info = mFirst; info != nullptr; info = info->mNext) {
    if (!info->IsEnd()) {
      const SAllocInfo allocInfo = DescribeBlock(info);
      callback(0, allocInfo, context);
      ++count;
    }
  }
  return count;
}

void CGameAllocatorHeap::NamedEvent(const char*) {}

void CGameAllocatorHeap::DumpStatistics(FPrintCallback print, const void* context, uint) const {
  print(0, kSF_None, context, "No statistics for %s heap\r\n", mName);
}

void CGameAllocatorHeap::FlushLogs() {}

uint CGameAllocatorHeap::GetFreeBinEntryForSize(size_t len) {
  return len >> kBinShift != 0 ? uint(kLastBin) : static_cast< uint >(CMath::LogBase2(len));
}

void CGameAllocatorHeap::RemoveEntryFromFreeList(SGameMemInfo* info) {
  UnlinkFromFreeList(GetFreeBinEntryForSize(info->GetLength()), info);
}

CGameAllocatorHeap::SGameMemInfo* CGameAllocatorHeap::FindFreeBlockFromTopOfHeap(size_t len) {
  for (SGameMemInfo* info = mLast; info != nullptr; info = info->GetPrev()) {
    if (!info->IsAllocated() && info->GetLength() >= len) {
      RemoveEntryFromFreeList(info);
      const size_t size = GetBlockSize(len);
      if (info->GetLength() <= size) {
        return info;
      }
      SGameMemInfo* next = info->mNext;
      SGameMemInfo* split = new (reinterpret_cast< uchar* >(next) - size)
          SGameMemInfo(Address(info) | SGameMemInfo::kGMI_Allocated, next);
      next->SetPrev(split);
      info->mNext = split;
      AddEntryToFreeList(info);
      return split;
    }
  }
  return nullptr;
}

CGameAllocatorHeap::SGameMemInfo* CGameAllocatorHeap::FindFreeBlock(size_t len) {
  uint bin = GetFreeBinEntryForSize(len);
  SGameMemInfo* best = nullptr;
  uint bestBin = 0;
  size_t bestRest = mEnd - mStart;
  for (SGameMemInfo* info = mBins[bin]; info != nullptr; info = info->mNextFree) {
    const size_t infoLen = info->GetLength();
    if (infoLen >= len && infoLen - len < bestRest) {
      bestRest = infoLen - len;
      best = info;
      bestBin = bin;
      if (bestRest < sizeof(SGameMemInfo)) {
        break;
      }
    }
  }
  if (best == nullptr) { // everything in the lists after it is big enough
    for (++bin; bin <= kLastBin; ++bin) {
      best = mBins[bin];
      if (best != nullptr) {
        bestBin = bin;
        break;
      }
    }
    if (best == nullptr) {
      return nullptr;
    }
  }
  UnlinkFromFreeList(bestBin, best);
  const size_t size = GetBlockSize(len);
  if (best->GetLength() > size) {
    SGameMemInfo* next = best->mNext;
    SGameMemInfo* split = new (reinterpret_cast< uchar* >(best) + size)
        SGameMemInfo(Address(best) | SGameMemInfo::kGMI_Allocated, next);
    next->SetPrev(split);
    best->mNext = split;
    AddEntryToFreeList(split);
  }
  return best;
}

void CGameAllocatorHeap::UnlinkFromFreeList(uint bin, SGameMemInfo* info) {
  if (info->mPrevFree == nullptr) {
    mBins[bin] = info->mNextFree;
  } else {
    info->mPrevFree->mNextFree = info->mNextFree;
  }
  if (info->mNextFree != nullptr) {
    info->mNextFree->mPrevFree = info->mPrevFree;
  }
  info->mPrev |= SGameMemInfo::kGMI_Allocated;
}

void CGameAllocatorHeap::LinkToFreeList(uint bin, SGameMemInfo* info) {
  info->mPrevFree = nullptr;
  info->mNextFree = mBins[bin];
  if (mBins[bin] != nullptr) {
    mBins[bin]->mPrevFree = info;
  }
  mBins[bin] = info;
  info->mPrev &= ~ulong(SGameMemInfo::kGMI_Allocated);
}

// What these two had to say was left out of the game.
void CGameAllocatorHeap::VerifyMemInfo(const SGameMemInfo* info) const {
  if (info != nullptr && !info->IsAllocated()) {
    const SGameMemInfo* free = mBins[GetFreeBinEntryForSize(info->GetLength())];
    while (free != nullptr && free != info) {
      free = free->mNextFree;
    }
  }
}

void CGameAllocatorHeap::PrintMemInfos() const {
  for (const SGameMemInfo* info = mFirst; info != nullptr; info = info->mNext) {
  }
}

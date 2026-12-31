#include "Kyoto/Alloc/CSmallBlockAllocator.hpp"

#include "rstl/new.hpp"

enum : size_t { kSheetSize = size_t(1) << 20 };

static inline uchar* AlignUp(const uchar* ptr) {
  return reinterpret_cast< uchar* >((reinterpret_cast< size_t >(ptr) + kSheetSize - 1) &
                                    ~(kSheetSize - 1));
}

static inline uchar* AlignDown(const uchar* ptr) {
  return reinterpret_cast< uchar* >(reinterpret_cast< size_t >(ptr) & ~(kSheetSize - 1));
}

CSmallBlockAllocator::SHeap::SHeap(void* ptr, size_t len, SHeap* next, void* unused)
: mStart(static_cast< uchar* >(ptr))
, mEnd(mStart + len)
, mNext(next)
, mUnused(static_cast< uchar* >(unused)) {}

CSmallBlockAllocator::CSmallBlockAllocator(const void* begin, const void* end)
: mBegin(static_cast< uchar* >(const_cast< void* >(begin)))
, mEnd(static_cast< uchar* >(const_cast< void* >(end)))
, mHeaps(nullptr)
, mNumAllocs(0) {}

size_t CSmallBlockAllocator::GetMemorySize() const {
  size_t result = 0;
  for (const SHeap* heap = mHeaps; heap != nullptr; heap = heap->mNext) {
    result += heap->mEnd - heap->mStart;
  }
  return result;
}

size_t CSmallBlockAllocator::GetUsableSize() const {
  size_t result = 0;
  for (const SHeap* heap = mHeaps; heap != nullptr; heap = heap->mNext) {
    result += AlignDown(heap->mEnd) - heap->mUnused;
  }
  return result + mAllocator.GetUsableSize(mBegin);
}

size_t CSmallBlockAllocator::GetLargestAvailableSize() const {
  for (const SHeap* heap = mHeaps; heap != nullptr; heap = heap->mNext) {
    if (heap->mUnused < AlignDown(heap->mEnd)) {
      return 0x1000;
    }
  }
  return mAllocator.GetLargestAvailableSize(mBegin);
}

void* CSmallBlockAllocator::Alloc(size_t len, size_t align) {
  void* ptr = mAllocator.Alloc(mBegin, len, align);
  if (ptr == nullptr) {
    if (mHeaps == nullptr || mHeaps->mUnused + kSheetSize > mHeaps->mEnd ||
        !mAllocator.Expand(mBegin, mHeaps->mUnused, kSheetSize)) {
      return nullptr;
    }
    mHeaps->mUnused += kSheetSize;
    ptr = mAllocator.Alloc(mBegin, len, align);
  }
  ++mNumAllocs;
  return ptr;
}

bool CSmallBlockAllocator::Free(void* ptr) {
  --mNumAllocs;
  mAllocator.Free(mBegin, ptr);
  return true;
}

bool CSmallBlockAllocator::Contains(const void* ptr) const {
  for (const SHeap* heap = mHeaps; heap != nullptr; heap = heap->mNext) {
    if (heap->mStart <= ptr && heap->mEnd > ptr) {
      return true;
    }
  }
  return false;
}

size_t CSmallBlockAllocator::GetSize(const void* ptr) const {
  return mAllocator.GetSize(mBegin, ptr);
}

uint CSmallBlockAllocator::Expand(void* ptr, size_t len) {
  uchar* start = AlignUp(static_cast< uchar* >(ptr));
  uchar* end = AlignDown(static_cast< uchar* >(ptr) + len);
  if (mBegin <= start && mEnd >= end && start + kSheetSize <= end &&
      mAllocator.Expand(mBegin, start, kSheetSize)) {
    mHeaps = new (mAllocator.Alloc(mBegin, sizeof(SHeap), alignof(SHeap)))
        SHeap(ptr, len, mHeaps, start + kSheetSize);
    return static_cast< uint >((end - start) / kSheetSize);
  }
  return 0;
}

void* CSmallBlockAllocator::Contract(size_t* len) {
  if (mNumAllocs != 0 || mHeaps == nullptr) {
    return nullptr;
  }
  SHeap* heap = mHeaps;
  uchar* start = heap->mStart;
  uchar* end = heap->mEnd;
  mHeaps = heap->mNext;
  mAllocator.Free(mBegin, heap);
  while (mAllocator.Contract(mBegin) != nullptr) {
  }
  if (len != nullptr) {
    *len = end - start;
  }
  return start;
}

bool CSmallBlockAllocator::HasExpansions() const { return mHeaps != nullptr; }

CSmallBlockAllocator::SBlockInfo CSmallBlockAllocator::GetBlockInfo(const void* ptr) const {
  for (const SHeap* heap = mHeaps; heap != nullptr; heap = heap->mNext) {
    if (heap->mStart <= ptr && heap->mEnd > ptr) {
      const NPowerBlock::SBlockInfo info = mAllocator.GetBlockInfo(mBegin, ptr);
      return SBlockInfo(
          static_cast< uint >((static_cast< const uchar* >(ptr) - heap->mStart) / kSheetSize), info);
    }
  }
  return SBlockInfo();
}

CSmallBlockAllocator::SAllocInfo CSmallBlockAllocator::GetAllocInfo(const void* ptr) const {
  for (const SHeap* heap = mHeaps; heap != nullptr; heap = heap->mNext) {
    if (heap->mStart <= ptr && heap->mEnd > ptr) {
      const NPowerBlock::SAllocInfo info = mAllocator.GetAllocInfo(mBegin, ptr);
      return SAllocInfo(info.mPtr, info.mSize, SAllocInfo::kAIF_Allocated);
    }
  }
  return SAllocInfo();
}

uint CSmallBlockAllocator::Enumerate(FEnumCallback callback, void* context) const {
  uint result = 0;
  for (const SHeap* heap = mHeaps; heap != nullptr; heap = heap->mNext) {
    const uchar* end = AlignDown(heap->mEnd);
    const uchar* sheet = AlignUp(heap->mStart);
    uint i = 0;
    for (; sheet < heap->mUnused; sheet += kSheetSize, ++i) {
      SEnumContext enumContext = {callback, context, i, heap};
      result += mAllocator.Enumerate(mBegin, sheet, kSheetSize, EnumCallbackPower, &enumContext);
    }
    for (sheet = heap->mUnused; sheet < end; sheet += kSheetSize, ++i) {
      SBlockInfo block;
      block.mSheet = i;
      const SAllocInfo alloc(sheet, kSheetSize, SAllocInfo::kAIF_Untouched);
      result += callback(block, alloc, context);
    }
  }
  return result;
}

uint CSmallBlockAllocator::EnumCallbackPower(const NPowerBlock::SBlockInfo& block,
                                             const NPowerBlock::SAllocInfo& alloc, void* context) {
  const SEnumContext* self = static_cast< const SEnumContext* >(context);
  uint flags = alloc.mAllocated ? uint(SAllocInfo::kAIF_Allocated) : 0;
  if (alloc.mHeader || alloc.mPtr == self->mHeap) {
    flags |= SAllocInfo::kAIF_Internal;
  }
  if (alloc.mUntouched) {
    flags |= SAllocInfo::kAIF_Untouched;
  }
  const SBlockInfo blockInfo(self->mSheet, block);
  const SAllocInfo allocInfo(alloc.mPtr, alloc.mSize, flags);
  return self->mCallback(blockInfo, allocInfo, self->mContext);
}

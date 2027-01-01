#include "Kyoto/Alloc/CAllocatorFrameExpandable.hpp"

static inline size_t RoundUp(size_t value, size_t unit) { return (value + unit - 1) & -unit; }

CAllocatorFrameExpandable::CAllocatorFrameExpandable(ulong alignment, ulong granularity,
                                                     FSizeCallback callback, const void* context)
: mAlignment(alignment)
, mGranularity(granularity)
, mSizeCallback(callback)
, mContext(context)
, mAllocator(nullptr)
, mMemory(nullptr)
, mSize(0)
, mTop(nullptr)
, mCount(0) {}

CAllocatorFrameExpandable::~CAllocatorFrameExpandable() {
  (void)HasAllocations(); // there was something here that came to nothing, likely an assertion
}

size_t CAllocatorFrameExpandable::GetMemorySize() const { return mSize; }

const void* CAllocatorFrameExpandable::GetMemoryBegin() const { return mMemory; }

const void* CAllocatorFrameExpandable::GetMemoryEnd() const {
  return mMemory != nullptr ? mMemory + mSize : nullptr;
}

bool CAllocatorFrameExpandable::HasAllocations() const {
  return mMemory != nullptr && mTop != mMemory + mSize;
}

size_t CAllocatorFrameExpandable::GetUsableSize() const {
  return mMemory != nullptr ? mTop - mMemory : 0;
}

CAllocatorFrameExpandable* CAllocatorFrameExpandable::Link(IAllocator* allocator) {
  mAllocator = allocator;
  return this;
}

void* CAllocatorFrameExpandable::Alloc(size_t len, size_t align, EHint, EScope, SDebugInfo*) {
  void* ptr = AllocUpper(len, align);
  if (ptr == nullptr && Expand(len, align)) {
    ptr = AllocUpper(len, align);
  }
  if (ptr != nullptr) {
    ++mCount;
  }
  return ptr;
}

void* CAllocatorFrameExpandable::AllocUpper(size_t len, size_t align) {
  if (mMemory == nullptr) {
    return nullptr;
  }
  uchar* ptr = reinterpret_cast< uchar* >((reinterpret_cast< size_t >(mTop) - len) & -align);
  if (mMemory > ptr) {
    return nullptr;
  }
  mTop = ptr;
  return ptr;
}

// Gets a first block, or a larger one if there isn't enough room.
bool CAllocatorFrameExpandable::Expand(size_t len, size_t align) {
  if (mMemory == nullptr) {
    const size_t size = RoundUp(len, mGranularity);
    void* memory = mAllocator->Alloc(size, mAlignment < align ? align : mAlignment, kHI_TopOfHeap,
                                     EScope(-1), nullptr);
    if (memory == nullptr) {
      return false;
    }
    mMemory = static_cast< uchar* >(memory);
    mSize = size;
    mTop = mMemory + size;
    return true;
  }
  const uchar* ptr =
      reinterpret_cast< const uchar* >((reinterpret_cast< size_t >(mTop) - len) & -align);
  if (mMemory <= ptr) {
    return false;
  }
  const size_t unit = mGranularity < mAlignment ? mAlignment : mGranularity;
  const size_t size = RoundUp(mMemory - ptr + mSize, unit);
  void* memory = mAllocator->Resize(mMemory, size, kPO_Front);
  if (memory == nullptr) {
    return false;
  }
  mMemory = static_cast< uchar* >(memory);
  mSize = size;
  return true;
}

bool CAllocatorFrameExpandable::Free(void* ptr) {
  if (!FreeUpper(ptr)) {
    return false;
  }
  --mCount;
  Collapse();
  return true;
}

// Only the newest one can be freed.
bool CAllocatorFrameExpandable::FreeUpper(void* ptr) {
  if (mTop != ptr) {
    return false;
  }
  mTop += mSizeCallback(ptr, mContext);
  return true;
}

// Gives back what isn't needed.
void CAllocatorFrameExpandable::Collapse() {
  if (mMemory == nullptr) {
    return;
  }
  uchar* end = mMemory + mSize;
  if (mTop == end) {
    mAllocator->Free(mMemory);
    mMemory = nullptr;
    mSize = 0;
    mTop = nullptr;
    return;
  }
  const size_t unit = mGranularity < mAlignment ? mAlignment : mGranularity;
  const size_t size = RoundUp(end - mTop, unit);
  if (void* memory = mAllocator->Resize(mMemory, size, kPO_Front)) {
    mMemory = static_cast< uchar* >(memory);
    mSize = size;
  }
}

bool CAllocatorFrameExpandable::Contains(const void* ptr) const {
  return mMemory != nullptr && mMemory <= ptr && mMemory + mSize > ptr;
}

size_t CAllocatorFrameExpandable::GetSize(const void*) const { return 0; }

bool CAllocatorFrameExpandable::ReleaseAll() {
  mTop = nullptr;
  mCount = 0;
  Collapse();
  return true;
}

bool CAllocatorFrameExpandable::QueryInterface(EInterfaceId id, void** out) {
  switch (id) {
  case kIID_Frame:
    *out = static_cast< IAllocatorFrame* >(this);
    return true;
  default:
    *out = nullptr;
    return false;
  }
}

bool CAllocatorFrameExpandable::ContainsLower(const void*) const { return false; }

void* CAllocatorFrameExpandable::GetTopLower() const { return mMemory; }

void* CAllocatorFrameExpandable::GetBottomLower() const { return mMemory; }

size_t CAllocatorFrameExpandable::GetCountLower() const { return 0; }

bool CAllocatorFrameExpandable::ContainsUpper(const void* ptr) const {
  return mMemory != nullptr && mTop <= ptr && mMemory + mSize > ptr;
}

void* CAllocatorFrameExpandable::GetTopUpper() const { return mTop; }

void* CAllocatorFrameExpandable::GetBottomUpper() const {
  return mMemory != nullptr ? mMemory + mSize : nullptr;
}

size_t CAllocatorFrameExpandable::GetCountUpper() const { return mCount; }

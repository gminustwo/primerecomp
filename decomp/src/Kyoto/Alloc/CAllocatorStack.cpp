#include "Kyoto/Alloc/CAllocatorStack.hpp"

enum { kUnit = 4, kMinSize = 4 };

static inline size_t RoundUp(size_t value) { return (value + kUnit - 1) & -size_t(kUnit); }

static inline uint Distance(const void* from, const void* to) {
  return uint(reinterpret_cast< size_t >(to)) - uint(reinterpret_cast< size_t >(from));
}

CAllocatorStack::CAllocatorStack(void* memory, size_t len)
: mFrame(memory, len), mHeadLower(nullptr), mHeadUpper(nullptr), mCountLower(0), mCountUpper(0) {}

CAllocatorStack::~CAllocatorStack() {
  (void)HasAllocations(); // there was something here that came to nothing, likely an assertion
}

bool CAllocatorStack::HasAllocations() const { return mFrame.HasAllocations(); }

size_t CAllocatorStack::GetUsableSize() const {
  const size_t available = mFrame.GetAvailable();
  return available >= sizeof(SBlock) ? available - sizeof(SBlock) : 0;
}

void* CAllocatorStack::Alloc(size_t len, size_t align, EHint hint, EScope, SDebugInfo* info) {
  if (len < kMinSize) {
    len = kMinSize;
  }
  return (hint & kHI_TopOfHeap) != 0 ? AllocUpper(len, align, info) : AllocLower(len, align, info);
}

// Fills in the header of new memory, and what the block before it says about where the next one is.
inline CAllocatorStack::SBlock* CAllocatorStack::LinkUpper(void* ptr, size_t len, SBlock* before) {
  SBlock* block = GetBlock(ptr);
  block->mLink = before == nullptr ? SBlock::kEnd : 0;
  if (before != nullptr) {
    block->mSize = Distance(ptr, before);
    before->mLink |= Distance(block, before);
  } else {
    block->mSize = uint(len);
  }
  return block;
}

inline CAllocatorStack::SBlock* CAllocatorStack::LinkLower(void* ptr, size_t len, SBlock* before) {
  SBlock* block = GetBlock(ptr);
  if (before != nullptr) {
    const uint distance = Distance(before, block);
    block->mLink = distance;
    block->mSize = uint(len);
    // Something is between the two because of the alignment.
    SBlock* after = before->After();
    if (after != block) {
      after->mLink = distance | SBlock::kEnd;
    }
  } else {
    block->mLink = SBlock::kEnd;
    block->mSize = uint(len);
  }
  return block;
}

void* CAllocatorStack::AllocUpper(size_t len, size_t align, SDebugInfo*) {
  const uchar* upper = mFrame.GetUpper();
  len = RoundUp(len);
  void* ptr = mFrame.AllocUpper(len, RoundUp(align));
  if (ptr == nullptr) {
    return nullptr;
  }
  if (mFrame.AllocUpper(sizeof(SBlock)) == nullptr) {
    mFrame.ReleaseUpper(upper);
    return nullptr;
  }
  mHeadUpper = LinkUpper(ptr, len, mHeadUpper);
  ++mCountUpper;
  return ptr;
}

void* CAllocatorStack::AllocLower(size_t len, size_t align, SDebugInfo*) {
  const uchar* lower = mFrame.GetLower();
  if (mFrame.AllocLower(sizeof(SBlock)) == nullptr) {
    return nullptr;
  }
  len = RoundUp(len);
  void* ptr = mFrame.AllocLower(len, RoundUp(align));
  if (ptr == nullptr) {
    mFrame.ReleaseLower(lower);
    return nullptr;
  }
  mHeadLower = LinkLower(ptr, len, mHeadLower);
  ++mCountLower;
  return ptr;
}

bool CAllocatorStack::Free(void* ptr) { return FreeLower(ptr) || FreeUpper(ptr); }

// Memory is only given back once everything allocated after it is free, too.
bool CAllocatorStack::FreeLower(void* ptr) {
  if (!mFrame.ContainsLower(ptr)) {
    return false;
  }
  GetBlock(ptr)->mLink |= SBlock::kFree;
  SBlock* head = mHeadLower;
  while (head != nullptr && head->IsFree()) {
    --mCountLower;
    head = head->PreviousLower();
  }
  mFrame.ReleaseLower(head != nullptr ? head->After() : nullptr);
  mHeadLower = head;
  return true;
}

bool CAllocatorStack::FreeUpper(void* ptr) {
  if (!mFrame.ContainsUpper(ptr)) {
    return false;
  }
  GetBlock(ptr)->mLink |= SBlock::kFree;
  SBlock* head = mHeadUpper;
  while (head != nullptr && head->IsFree()) {
    --mCountUpper;
    head = head->PreviousUpper();
  }
  mFrame.ReleaseUpper(head);
  mHeadUpper = head;
  return true;
}

bool CAllocatorStack::Contains(const void* ptr) const { return mFrame.Contains(ptr); }

size_t CAllocatorStack::GetSize(const void* ptr) const { return GetBlock(ptr)->mSize; }

void* CAllocatorStack::Resize(const void* ptr, size_t len, EPosition position) {
  switch (position) {
  case kPO_Front:
    if (IsHeadUpper(ptr)) {
      return ResizeHeadUpper(len);
    }
    break;
  case kPO_Back:
    if (IsHeadLower(ptr)) {
      return ResizeHeadLower(len);
    }
    break;
  }
  return nullptr;
}

bool CAllocatorStack::IsHeadLower(const void* ptr) const {
  return mHeadLower != nullptr && mHeadLower->GetMemory() == ptr;
}

void* CAllocatorStack::ResizeHeadLower(size_t len) {
  SBlock* head = mHeadLower;
  if (head == nullptr) {
    return nullptr;
  }
  SBlock* before = head->PreviousLower();
  const uchar* lower = mFrame.GetLower();
  mFrame.ReleaseLower(head);
  if (mFrame.AllocLower(sizeof(SBlock)) != nullptr) {
    len = RoundUp(len);
    void* ptr = mFrame.AllocLower(len);
    if (ptr != nullptr) {
      mHeadLower = LinkLower(ptr, len, before);
      return ptr;
    }
  }
  mFrame.ReleaseLower(lower);
  return nullptr;
}

bool CAllocatorStack::IsHeadUpper(const void* ptr) const {
  return mHeadUpper != nullptr && mHeadUpper->GetMemory() == ptr;
}

void* CAllocatorStack::ResizeHeadUpper(size_t len) {
  SBlock* head = mHeadUpper;
  if (head == nullptr) {
    return nullptr;
  }
  SBlock* before = head->PreviousUpper();
  const uchar* upper = mFrame.GetUpper();
  mFrame.ReleaseUpper(head->After());
  len = RoundUp(len);
  void* ptr = mFrame.AllocUpper(len);
  if (ptr != nullptr && mFrame.AllocUpper(sizeof(SBlock)) != nullptr) {
    mHeadUpper = LinkUpper(ptr, len, before);
    return ptr;
  }
  mFrame.ReleaseUpper(upper);
  return nullptr;
}

bool CAllocatorStack::ReleaseAll() {
  mFrame.ReleaseAll();
  mCountLower = 0;
  mCountUpper = 0;
  mHeadLower = nullptr;
  mHeadUpper = nullptr;
  return true;
}

bool CAllocatorStack::QueryInterface(EInterfaceId id, void** out) {
  switch (id) {
  case kIID_Enumerate:
    *out = static_cast< IAllocatorEnumerate* >(this);
    return true;
  case kIID_Frame:
    *out = static_cast< IAllocatorFrame* >(this);
    return true;
  default:
    *out = nullptr;
    return false;
  }
}

bool CAllocatorStack::ContainsLower(const void* ptr) const { return mFrame.ContainsLower(ptr); }

void* CAllocatorStack::GetTopLower() const { return const_cast< uchar* >(mFrame.GetLower()); }

void* CAllocatorStack::GetBottomLower() const { return const_cast< uchar* >(mFrame.GetStart()); }

size_t CAllocatorStack::GetCountLower() const { return mCountLower; }

bool CAllocatorStack::ContainsUpper(const void* ptr) const { return mFrame.ContainsUpper(ptr); }

void* CAllocatorStack::GetTopUpper() const { return const_cast< uchar* >(mFrame.GetUpper()); }

void* CAllocatorStack::GetBottomUpper() const { return const_cast< uchar* >(mFrame.GetEnd()); }

size_t CAllocatorStack::GetCountUpper() const { return mCountUpper; }

void CAllocatorStack::SetNoLeak(const void*) const {}

void CAllocatorStack::ClrNoLeak(const void*) const {}

bool CAllocatorStack::GetNoLeak(const void*) const { return true; }

IAllocatorEnumerate::SAllocInfo CAllocatorStack::GetAllocInfo(const void* ptr) const {
  const SBlock* block = GetBlock(ptr);
  const void* after;
  if (mFrame.ContainsLower(ptr)) {
    if (IsHeadLower(ptr)) {
      after = mFrame.GetLower();
    } else {
      after = block->NextLower();
    }
  } else {
    after = block->PreviousUpper();
    if (after == nullptr) {
      after = mFrame.GetEnd();
    }
  }
  SAllocInfo info;
  info.mPtr = block;
  info.mSize = static_cast< const uchar* >(after) - reinterpret_cast< const uchar* >(block);
  info.mFlags = block->IsFree() ? 0 : SAllocInfo::kAIF_Allocated;
  return info;
}

int CAllocatorStack::EnumAllocations(FEnumCallback callback, const void* context, bool) const {
  int count = 1;
  if (const SBlock* head = mHeadLower) {
    const SBlock* block = head;
    while (const SBlock* before = block->PreviousLower()) {
      block = before;
    }
    for (; block != head; block = block->NextLower()) {
      const SAllocInfo info = GetAllocInfo(block->GetMemory());
      callback(0, info, context);
      ++count;
    }
    const SAllocInfo info = GetAllocInfo(head->GetMemory());
    callback(0, info, context);
    ++count;
  }
  {
    SAllocInfo unused;
    unused.mPtr = mFrame.GetLower();
    unused.mSize = mFrame.GetAvailable();
    callback(0, unused, context);
  }
  // The newest block's distance is 0, so this never ends when there are two.
  for (const SBlock* block = mHeadUpper; block != nullptr; block = block->PreviousLower()) {
    const SAllocInfo info = GetAllocInfo(block->GetMemory());
    callback(0, info, context);
    ++count;
  }
  return count;
}

CAllocatorStackHelper::CAllocatorStackHelper() {}

void CAllocatorStackHelper::Alloc(size_t len, size_t align, uint, uint) {
  // The header.
  if (mNext != nullptr) {
    mNext->Alloc(8, 1, 0, 0);
  } else {
    mSize += 8;
  }
  if (len < kMinSize) {
    len = kMinSize;
  }
  len = RoundUp(len) + RoundUp(align) - 1;
  if (mNext != nullptr) {
    mNext->Alloc(len, 1, 0, 0);
  } else {
    mSize += len;
  }
}

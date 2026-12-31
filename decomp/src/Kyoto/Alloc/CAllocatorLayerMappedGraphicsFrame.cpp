#include "Kyoto/Alloc/CAllocatorLayerMappedGraphicsFrame.hpp"

#include "Kyoto/Alloc/CMappedGraphics.hpp"
#include "Kyoto/Alloc/CMemorySys.hpp"

enum { kMinSize = 8 };

static inline size_t RoundUp(size_t value, size_t unit) { return (value + unit - 1) & -unit; }
static inline size_t Max(size_t a, size_t b) { return a > b ? a : b; }

class CAllocatorLayerMappedGraphicsFrame::CMappedSwizzled : public CMappedGraphics {
public:
  enum EFlag {
    kFree = 1, // but one after it is still in use
    kEnd = 2,  // the oldest one
    kFlags = kFree | kEnd,
  };

  inline CMappedSwizzled(CGraphicsMemoryPool& pool, void* ptr, ulong size, CMappedSwizzled* before)
  : CMappedGraphics(pool, ptr, size)
  , mLink(before != nullptr ? uint(reinterpret_cast< size_t >(this)) - uint(reinterpret_cast< size_t >(before))
                            : uint(kEnd)) {}

  bool IsType(IMappedMemory::EType type) const override {
    return (type & kMT_Swizzled) != 0 || ((type & kMT_Graphics) != 0 && (type & kMT_Small) == 0);
  }

  inline void SetFree() { mLink |= kFree; }
  inline bool IsFree() const { return (mLink & kFree) != 0; }
  inline CMappedSwizzled* GetPrevious() const {
    return (mLink & kEnd) != 0
               ? nullptr
               : reinterpret_cast< CMappedSwizzled* >(reinterpret_cast< size_t >(this) -
                                                      (mLink & ~uint(kFlags)));
  }
  inline SAllocInfo GetInfo(const SDebugInfo* debugInfo) const {
    SAllocInfo info;
    info.mPtr = GetAddress();
    info.mSize = GetSize();
    info.mFlags = IsFree() ? 0 : SAllocInfo::kAIF_Allocated;
    info.mDebugInfo = debugInfo;
    return info;
  }

private:
  uint mLink; // flags, and how far away the one allocated before it is
};

CAllocatorLayerMappedGraphicsFrame::CAllocatorLayerMappedGraphicsFrame(void* memory, ulong size,
                                                                       IMappedMemory::EType type,
                                                                       ETrackDebugInfo)
: CAllocatorLayerMappedGraphics(memory, size, type)
, mFrame(GetAlignment(), GetGranularity(), SizeCallbackMappedSwizzled, this) {
  CMemorySys::GetDebugLayers(); // nothing comes of it here
  mFrameAllocator = &mFrame;
  mHead = nullptr;
}

ulong CAllocatorLayerMappedGraphicsFrame::SizeCallbackMappedSwizzled(const void* ptr,
                                                                     const void* context) {
  const CAllocatorLayerMappedGraphicsFrame* layer =
      static_cast< const CAllocatorLayerMappedGraphicsFrame* >(context);
  const CMappedSwizzled* before = layer->mHead->GetPrevious();
  const void* end = before != nullptr ? static_cast< const IMappedMemory* >(before)->GetAddress()
                                      : layer->mFrame.GetMemoryEnd();
  return static_cast< const uchar* >(end) - static_cast< const uchar* >(ptr);
}

CAllocatorLayerMappedGraphicsFrame::~CAllocatorLayerMappedGraphicsFrame() {
  (void)mHead; // there was something here that came to nothing, likely an assertion
}

IAllocator* CAllocatorLayerMappedGraphicsFrame::Link(IAllocator* allocator,
                                                     ELayerOwnsLinkedAllocator owns) {
  mFrame.Link(allocator);
  mAllocator = allocator;
  mOwns = owns;
  return this;
}

bool CAllocatorLayerMappedGraphicsFrame::ReleaseAll() {
  mFrameAllocator->ReleaseAll();
  mHead = nullptr;
  return mAllocator->ReleaseAll();
}

bool CAllocatorLayerMappedGraphicsFrame::QueryInterface(EInterfaceId id, void** out) {
  switch (id) {
  case kIID_Enumerate:
    *out = static_cast< IAllocatorEnumerate* >(this);
    return true;
  default:
    return CAllocatorLayerMappedGraphics::QueryInterface(id, out);
  }
}

IMappedMemory* CAllocatorLayerMappedGraphicsFrame::AllocMappedMemory(size_t len, size_t align,
                                                                     EHint hint,
                                                                     IMappedMemory::EType type,
                                                                     SDebugInfo* info) {
  if ((type & kMT_Swizzled) != 0 && HasPool(type)) {
    if ((type & kMT_Packed) != 0) {
      return AllocMappedSwizzled(Max(len, kMinSize), align, hint, info);
    }
    if ((type & kMT_Pages) != 0) {
      const size_t size = RoundUp(Max(len, kMinSize), GetGranularity());
      return AllocMappedSwizzled(size, Max(align, GetAlignment()), hint, info);
    }
  }
  return CAllocatorLayerMappedGraphics::AllocMappedMemory(len, align, hint, type, info);
}

IMappedMemory* CAllocatorLayerMappedGraphicsFrame::AllocMappedSwizzled(size_t len, size_t align,
                                                                       EHint hint,
                                                                       SDebugInfo* info) {
  void* mapped = mAllocator->Alloc(sizeof(CMappedSwizzled), alignof(CMappedSwizzled),
                                   EHint(hint & ~kHI_TopOfHeap), EScope(-1), nullptr);
  if (mapped == nullptr) {
    return nullptr;
  }
  void* memory = mFrameAllocator->Alloc(len, align, kHI_TopOfHeap, EScope(-1), info);
  if (memory == nullptr) {
    mAllocator->Free(mapped);
    return nullptr;
  }
  mHead = ::new (mapped) CMappedSwizzled(Pool(), memory, len, mHead);
  return mHead;
}

bool CAllocatorLayerMappedGraphicsFrame::FreeMappedMemory(IMappedMemory* memory) {
  if (memory->IsType(IMappedMemory::EType(kMT_Swizzled))) {
    return FreeMappedSwizzled(memory);
  }
  return CAllocatorLayerMappedGraphics::FreeMappedMemory(memory);
}

bool CAllocatorLayerMappedGraphicsFrame::FreeMappedSwizzled(IMappedMemory* memory) {
  static_cast< CMappedSwizzled* >(memory)->SetFree();
  while (mHead != nullptr && mHead->IsFree()) {
    CMappedSwizzled* head = mHead;
    IMappedMemory* mapped = head;
    if (mFrameAllocator->Free(mapped->Address())) {
      mapped->~IMappedMemory();
      mAllocator->Free(mapped);
    }
    mHead = head->GetPrevious(); // read after it is gone
  }
  return true;
}

bool CAllocatorLayerMappedGraphicsFrame::ContainsMappedMemory(const IMappedMemory* memory) const {
  if (memory->IsType(IMappedMemory::EType(kMT_Swizzled))) {
    return ContainsMappedSwizzled(memory);
  }
  return CAllocatorLayerMappedGraphics::ContainsMappedMemory(memory);
}

bool CAllocatorLayerMappedGraphicsFrame::ContainsMappedSwizzled(const IMappedMemory* memory) const {
  return mFrameAllocator->Contains(memory->GetAddress());
}

IAllocator::SDebugInfo
CAllocatorLayerMappedGraphicsFrame::GetDebugInfoMappedMemory(const IMappedMemory* memory) const {
  if (memory->IsType(IMappedMemory::EType(kMT_Swizzled))) {
    return GetDebugInfoMappedSwizzled(memory);
  }
  return CAllocatorLayerMappedGraphics::GetDebugInfoMappedMemory(memory);
}

IAllocator::SDebugInfo
CAllocatorLayerMappedGraphicsFrame::GetDebugInfoMappedSwizzled(const IMappedMemory* memory) const {
  return mFrameAllocator->GetDebugInfo(memory->GetAddress());
}

// The interface of the allocator below, not this one's.
inline bool CAllocatorLayerMappedGraphicsFrame::QueryNext(IAllocatorEnumerate** next) const {
  return const_cast< CAllocatorLayerMappedGraphicsFrame* >(this)
      ->CAllocatorLayerMappedGraphics::QueryInterface(kIID_Enumerate, reinterpret_cast< void** >(next));
}

void CAllocatorLayerMappedGraphicsFrame::SetNoLeak(const void* ptr) const {
  IAllocatorEnumerate* next = nullptr;
  if (QueryNext(&next)) {
    next->SetNoLeak(ptr);
  }
}

void CAllocatorLayerMappedGraphicsFrame::ClrNoLeak(const void* ptr) const {
  IAllocatorEnumerate* next = nullptr;
  if (QueryNext(&next)) {
    next->ClrNoLeak(ptr);
  }
}

bool CAllocatorLayerMappedGraphicsFrame::GetNoLeak(const void* ptr) const {
  IAllocatorEnumerate* next = nullptr;
  if (QueryNext(&next)) {
    return next->GetNoLeak(ptr);
  }
  return true;
}

IAllocatorEnumerate::SAllocInfo
CAllocatorLayerMappedGraphicsFrame::GetAllocInfo(const void* ptr) const {
  IAllocatorEnumerate* next = nullptr;
  if (QueryNext(&next)) {
    return next->GetAllocInfo(ptr);
  }
  return SAllocInfo();
}

int CAllocatorLayerMappedGraphicsFrame::EnumAllocations(FEnumCallback callback, const void* context,
                                                        bool x18) const {
  IAllocatorEnumerate* next = nullptr;
  if (QueryNext(&next)) {
    const SEnumContext own = {this, callback, context, x18, nullptr};
    return next->EnumAllocations(EnumCallbackSwizzledFrame, &own, x18);
  }
  return EnumAllocationsAllocInfo(callback, context, x18);
}

// Tells about what is in the stack's block instead of the block.
bool CAllocatorLayerMappedGraphicsFrame::EnumCallbackSwizzledFrame(int heap, const SAllocInfo& info,
                                                                   const void* context) {
  const SEnumContext& own = *static_cast< const SEnumContext* >(context);
  const uchar* begin = static_cast< const uchar* >(own.mLayer->mFrame.GetMemoryBegin());
  const uchar* ptr = static_cast< const uchar* >(info.mPtr);
  if (ptr <= begin && ptr + info.mSize > begin) {
    own.mLayer->EnumAllocationsAllocInfo(own.mCallback, own.mContext, own.x18_);
    return true;
  }
  return own.mCallback(heap, info, own.mContext);
}

int CAllocatorLayerMappedGraphicsFrame::EnumAllocationsAllocInfo(FEnumCallback callback,
                                                                 const void* context, bool x18) const {
  IAllocatorEnumerate* frame = nullptr;
  if (mFrameAllocator->QueryInterface(kIID_Enumerate, reinterpret_cast< void** >(&frame))) {
    const SEnumContext own = {this, callback, context, x18, nullptr};
    return frame->EnumAllocations(EnumCallbackAllocInfo, &own, x18);
  }
  const CMappedSwizzled* mapped = mHead;
  {
    const void* end = mapped != nullptr ? static_cast< const IMappedMemory* >(mapped)->GetAddress()
                                        : mFrame.GetMemoryEnd();
    SAllocInfo info;
    info.mPtr = mFrame.GetMemoryBegin();
    info.mSize = static_cast< const uchar* >(end) - static_cast< const uchar* >(info.mPtr);
    callback(0, info, context);
  }
  int count = 1;
  for (; mapped != nullptr; mapped = mapped->GetPrevious()) {
    const SAllocInfo info = mapped->GetInfo(nullptr);
    callback(0, info, context);
    ++count;
  }
  return count;
}

bool CAllocatorLayerMappedGraphicsFrame::EnumCallbackAllocInfo(int heap, const SAllocInfo& info,
                                                               const void* context) {
  const SEnumContext& own = *static_cast< const SEnumContext* >(context);
  if (const CMappedSwizzled* mapped = own.mNext) {
    own.mNext = mapped->GetPrevious();
    const FEnumCallback callback = own.mCallback;
    const SAllocInfo mine = mapped->GetInfo(info.mDebugInfo);
    return callback(heap, mine, own.mContext);
  }
  own.mNext = own.mLayer->mHead;
  return own.mCallback(heap, info, own.mContext);
}

CAllocatorLayerMappedGraphicsFrameHelper::CAllocatorLayerMappedGraphicsFrameHelper(
    CAllocatorHelper* next)
: CAllocatorLayerMappedGraphicsHelper(next) {}

void CAllocatorLayerMappedGraphicsFrameHelper::Alloc(size_t len, size_t align, uint hint,
                                                     uint type) {
  if ((type & kMT_Swizzled) != 0) {
    typedef CAllocatorLayerMappedGraphicsFrame::CMappedSwizzled CMapped;
    CAllocatorLayerMappedGraphicsHelper::Alloc(sizeof(CMapped), alignof(CMapped), hint, 0);
    if ((type & kMT_Packed) != 0) {
      mFrame.Alloc(Max(len, kMinSize), align, 0, 0);
      return;
    }
    if ((type & kMT_Pages) != 0) {
      const size_t size =
          RoundUp(Max(len, kMinSize), CAllocatorLayerMappedGraphics::GetGranularity());
      mFrame.Alloc(size, Max(align, CAllocatorLayerMappedGraphics::GetAlignment()), 0, 0);
      return;
    }
  }
  CAllocatorLayerMappedGraphicsHelper::Alloc(len, align, hint, type);
}

size_t CAllocatorLayerMappedGraphicsFrameHelper::CalcHeapSize(size_t len, size_t align) const {
  len = RoundUp(len, CAllocatorLayerMappedGraphics::GetAlignment());
  align = RoundUp(align, CAllocatorLayerMappedGraphics::GetGranularity());
  return CAllocatorLayerMappedGraphicsHelper::CalcHeapSize(len, align) +
         mFrame.CalcHeapSize(len, align);
}

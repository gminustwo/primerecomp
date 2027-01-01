#include "Kyoto/Alloc/CAllocatorLayerMappedGraphics.hpp"

#include "Kyoto/Alloc/CMappedGraphics.hpp"
#include "Kyoto/Graphics/NVNUtil.hpp"

static inline ulong RoundUp(ulong value, ulong unit) { return (value + unit - 1) & -unit; }

CAllocatorLayerMappedGraphics::CAllocatorLayerMappedGraphics(void* memory, ulong size,
                                                             IMappedMemory::EType type)
: mPool() {
  const uint flags = HasPool(type) ? NVNUtil::get_mem_flags_for_random_cpu_access(size) : 0;
  ::new (static_cast< void* >(mPool)) CGraphicsMemoryPool(memory, size, flags);
}

CAllocatorLayerMappedGraphics::~CAllocatorLayerMappedGraphics() {
  CAllocatorLayerMappedGraphics::Pool().~CGraphicsMemoryPool();
}

CGraphicsMemoryPool& CAllocatorLayerMappedGraphics::Pool() {
  return *reinterpret_cast< CGraphicsMemoryPool* >(mPool);
}

const CGraphicsMemoryPool& CAllocatorLayerMappedGraphics::GetPool() const {
  return *reinterpret_cast< const CGraphicsMemoryPool* >(mPool);
}

ulong CAllocatorLayerMappedGraphics::GetAlignment() { return CGraphicsMemoryPool::GetAlignment(); }

ulong CAllocatorLayerMappedGraphics::GetGranularity() {
  return CGraphicsMemoryPool::GetGranularity();
}

ulong CAllocatorLayerMappedGraphics::GetMemorySize() const { return GetPool().GetMemorySize(); }

const void* CAllocatorLayerMappedGraphics::GetMemoryBegin() const {
  return GetPool().GetMemoryBegin();
}

const void* CAllocatorLayerMappedGraphics::GetMemoryEnd() const {
  return GetPool().GetMemoryEnd();
}

void* CAllocatorLayerMappedGraphics::Memory() { return Pool().Memory(); }

bool CAllocatorLayerMappedGraphics::QueryInterface(EInterfaceId id, void** out) {
  if (id == kIID_MappedMemory) {
    *out = static_cast< IAllocatorMappedMemory* >(this);
    return true;
  }
  return mAllocator->QueryInterface(id, out);
}

IMappedMemory* CAllocatorLayerMappedGraphics::AllocMappedMemory(size_t len, size_t align,
                                                                EHint hint,
                                                                IMappedMemory::EType type,
                                                                SDebugInfo* info) {
  if ((type & kMT_Swizzled) != 0 && HasPool(type)) {
    const ulong size = RoundUp(len, CGraphicsMemoryPool::GetGranularity());
    const ulong least = CGraphicsMemoryPool::GetAlignment();
    return AllocMappedGraphics(size, align > least ? align : least, hint, info);
  }
  if ((type & kMT_Small) != 0 && HasPool(type)) {
    return AllocMappedGraphics(len, align, hint, info);
  }
  IAllocatorMappedMemory* next = nullptr;
  if (!mAllocator->QueryInterface(kIID_MappedMemory, reinterpret_cast< void** >(&next))) {
    return nullptr;
  }
  return next->AllocMappedMemory(len, align, hint, type, info);
}

bool CAllocatorLayerMappedGraphics::HasPool(IMappedMemory::EType type) const {
  return (type & kMT_AnyPool) != 0;
}

IMappedMemory* CAllocatorLayerMappedGraphics::AllocMappedGraphics(size_t len, size_t align,
                                                                  EHint hint, SDebugInfo* info) {
  void* memory = mAllocator->Alloc(len, align, hint, EScope(-1), info);
  if (memory == nullptr) {
    return nullptr;
  }
  void* mapped =
      mAllocator->Alloc(sizeof(CMappedGraphics), alignof(CMappedGraphics), hint, EScope(-1), nullptr);
  if (mapped == nullptr) {
    mAllocator->Free(memory);
    return nullptr;
  }
  return ::new (mapped) CMappedGraphics(Pool(), memory, len);
}

bool CAllocatorLayerMappedGraphics::FreeMappedMemory(IMappedMemory* memory) {
  if (memory->IsType(IMappedMemory::EType(kMT_Graphics))) {
    return FreeMappedGraphics(memory);
  }
  IAllocatorMappedMemory* next = nullptr;
  return mAllocator->QueryInterface(kIID_MappedMemory, reinterpret_cast< void** >(&next)) &&
         next->FreeMappedMemory(memory);
}

bool CAllocatorLayerMappedGraphics::FreeMappedGraphics(IMappedMemory* memory) {
  if (!mAllocator->Free(memory->Address())) {
    return false;
  }
  memory->~IMappedMemory();
  return mAllocator->Free(memory);
}

bool CAllocatorLayerMappedGraphics::ContainsMappedMemory(const IMappedMemory* memory) const {
  if (memory->IsType(IMappedMemory::EType(kMT_Graphics))) {
    return ContainsMappedGraphics(memory);
  }
  IAllocatorMappedMemory* next = nullptr;
  return mAllocator->QueryInterface(kIID_MappedMemory, reinterpret_cast< void** >(&next)) &&
         next->ContainsMappedMemory(memory);
}

bool CAllocatorLayerMappedGraphics::ContainsMappedGraphics(const IMappedMemory* memory) const {
  return mAllocator->Contains(memory->GetAddress());
}

IAllocator::SDebugInfo
CAllocatorLayerMappedGraphics::GetDebugInfoMappedMemory(const IMappedMemory* memory) const {
  if (memory->IsType(IMappedMemory::EType(kMT_Graphics))) {
    return GetDebugInfoMappedGraphics(memory);
  }
  IAllocatorMappedMemory* next = nullptr;
  if (mAllocator->QueryInterface(kIID_MappedMemory, reinterpret_cast< void** >(&next))) {
    return next->GetDebugInfoMappedMemory(memory);
  }
  return SDebugInfo();
}

IAllocator::SDebugInfo
CAllocatorLayerMappedGraphics::GetDebugInfoMappedGraphics(const IMappedMemory* memory) const {
  return mAllocator->GetDebugInfo(memory->GetAddress());
}

CAllocatorLayerMappedGraphicsHelper::CAllocatorLayerMappedGraphicsHelper(CAllocatorHelper* next)
: CAllocatorHelper(next) {}

void CAllocatorLayerMappedGraphicsHelper::Alloc(size_t len, size_t align, uint hint, uint type) {
  if ((type & kMT_Swizzled) != 0) {
    len = RoundUp(len, CGraphicsMemoryPool::GetGranularity());
    const ulong least = CGraphicsMemoryPool::GetAlignment();
    align = align > least ? align : least;
  }
  CAllocatorHelper::Alloc(len, align, hint, type);
  if ((type & (kMT_Swizzled | kMT_Small)) != 0) {
    CAllocatorHelper::Alloc(sizeof(CMappedGraphics), alignof(CMappedGraphics), hint, type); // what says where it is
  }
}

size_t CAllocatorLayerMappedGraphicsHelper::CalcHeapSize(size_t len, size_t align) const {
  len = RoundUp(len, CGraphicsMemoryPool::GetAlignment());
  align = RoundUp(align, CGraphicsMemoryPool::GetGranularity());
  return CAllocatorHelper::CalcHeapSize(len, align);
}

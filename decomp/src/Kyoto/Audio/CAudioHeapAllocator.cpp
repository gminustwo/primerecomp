#include "Kyoto/Audio/CAudioHeapAllocator.hpp"

// The name is a guess.
class CScopedReaderLock {
public:
  inline explicit CScopedReaderLock(CReaderWriterLock& lock) : mLock(lock) { mLock.AcquireReaderLock(); }
  inline ~CScopedReaderLock() { mLock.ReleaseReaderLock(); }

private:
  CReaderWriterLock& mLock;
};

static inline IAllocator* AddLayer(CAllocatorLayer& layer, IAllocator& heap) {
  return layer.Link(&heap, CAllocatorLayer::kLOLA_No);
}

CAudioHeapAllocator::CAudioHeapAllocator(void* memory, size_t len)
: mLayer(memory, len)
, mHeap("CAudioHeapAllocator")
, mAllocator(AddLayer(mLayer, mHeap)) {
  mAllocator->Initialize();
  mAllocator->Startup();
  IAllocatorExpandable* expandable = nullptr;
  if (mAllocator->QueryInterface(kIID_Expandable, reinterpret_cast< void** >(&expandable))) {
    expandable->Expand(mLayer.Memory(), uint(mLayer.GetMemorySize()));
  }
}

CAudioHeapAllocator::~CAudioHeapAllocator() {
  IAllocatorExpandable* expandable = nullptr;
  if (mAllocator->QueryInterface(kIID_Expandable, reinterpret_cast< void** >(&expandable))) {
    expandable->Contract(nullptr);
  }
  mAllocator->Shutdown();
}

void* CAudioHeapAllocator::Alloc(size_t len, size_t align, EHint hint, EScope scope, SDebugInfo* info) {
  CScopedWriterLock lock(mLock);
  return mAllocator->Alloc(len, align, hint, scope, info);
}

bool CAudioHeapAllocator::Free(void* ptr) {
  CScopedWriterLock lock(mLock);
  return mAllocator->Free(ptr);
}

bool CAudioHeapAllocator::Contains(const void* ptr) const {
  CScopedReaderLock lock(mLock);
  return mAllocator->Contains(ptr);
}

size_t CAudioHeapAllocator::GetSize(const void* ptr) const {
  CScopedReaderLock lock(mLock);
  return mAllocator->GetSize(ptr);
}

IAllocator::SDebugInfo CAudioHeapAllocator::GetDebugInfo(const void* ptr) const {
  CScopedReaderLock lock(mLock);
  return mAllocator->GetDebugInfo(ptr);
}

void* CAudioHeapAllocator::Resize(const void* ptr, size_t len, EPosition position) {
  CScopedWriterLock lock(mLock);
  return mAllocator->Resize(ptr, len, position);
}

bool CAudioHeapAllocator::ReleaseAll() {
  CScopedWriterLock lock(mLock);
  return mAllocator->ReleaseAll();
}

bool CAudioHeapAllocator::QueryInterface(EInterfaceId id, void** out) {
  if (id == kIID_MappedMemory) {
    *out = static_cast< IAllocatorMappedMemory* >(this);
    return true;
  }
  return mAllocator->QueryInterface(id, out);
}

IMappedMemory* CAudioHeapAllocator::AllocMappedMemory(size_t len, size_t align, EHint hint, IMappedMemory::EType type,
                                                      SDebugInfo* info) {
  CScopedWriterLock lock(mLock);
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator->QueryInterface(kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    return mapped->AllocMappedMemory(len, align, hint, type, info);
  }
  return nullptr;
}

bool CAudioHeapAllocator::FreeMappedMemory(IMappedMemory* memory) {
  CScopedWriterLock lock(mLock);
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator->QueryInterface(kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    return mapped->FreeMappedMemory(memory);
  }
  return false;
}

bool CAudioHeapAllocator::ContainsMappedMemory(const IMappedMemory* memory) const {
  CScopedReaderLock lock(mLock);
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator->QueryInterface(kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    return mapped->ContainsMappedMemory(memory);
  }
  return false;
}

IAllocator::SDebugInfo CAudioHeapAllocator::GetDebugInfoMappedMemory(const IMappedMemory* memory) const {
  CScopedReaderLock lock(mLock);
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator->QueryInterface(kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    return mapped->GetDebugInfoMappedMemory(memory);
  }
  return SDebugInfo();
}

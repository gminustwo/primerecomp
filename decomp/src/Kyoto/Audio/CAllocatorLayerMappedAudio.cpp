#include "Kyoto/Audio/CAllocatorLayerMappedAudio.hpp"

#include "Kyoto/Audio/CMappedAudio.hpp"
#include "rstl/construct.hpp"

CAllocatorLayerMappedAudio::CAllocatorLayerMappedAudio(void* memory, size_t len) : mPool(memory, len) {}

CAllocatorLayerMappedAudio::~CAllocatorLayerMappedAudio() {}

size_t CAllocatorLayerMappedAudio::GetAlignment() { return CAudioMemoryPool::GetAlignment(); }

size_t CAllocatorLayerMappedAudio::GetGranularity() { return CAudioMemoryPool::GetGranularity(); }

size_t CAllocatorLayerMappedAudio::GetMemorySize() const { return mPool.GetMemorySize(); }

const void* CAllocatorLayerMappedAudio::GetMemoryBegin() const { return mPool.GetMemoryBegin(); }

const void* CAllocatorLayerMappedAudio::GetMemoryEnd() const { return mPool.GetMemoryEnd(); }

void* CAllocatorLayerMappedAudio::Memory() { return mPool.Memory(); }

CAudioMemoryPool& CAllocatorLayerMappedAudio::Pool() { return mPool; }

const CAudioMemoryPool& CAllocatorLayerMappedAudio::GetPool() const { return mPool; }

bool CAllocatorLayerMappedAudio::QueryInterface(EInterfaceId id, void** out) {
  if (id == kIID_MappedMemory) {
    *out = static_cast< IAllocatorMappedMemory* >(this);
    return true;
  }
  return mAllocator->QueryInterface(id, out);
}

IMappedMemory* CAllocatorLayerMappedAudio::AllocMappedMemory(size_t len, size_t align, EHint hint,
                                                             IMappedMemory::EType type, SDebugInfo* info) {
  if (type == IMappedMemory::kMT_Audio) {
    return AllocMappedAudio(len, align, hint, info);
  }
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator->QueryInterface(kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    return mapped->AllocMappedMemory(len, align, hint, type, info);
  }
  return nullptr;
}

CMappedAudio* CAllocatorLayerMappedAudio::AllocMappedAudio(size_t len, size_t align, EHint hint, SDebugInfo* info) {
  void* memory = mAllocator->Alloc(len, align, hint, EScope(-1), info);
  if (memory == nullptr) {
    return nullptr;
  }
  void* object = mAllocator->Alloc(sizeof(CMappedAudio), alignof(CMappedAudio), hint, EScope(-1), nullptr);
  if (object == nullptr) {
    mAllocator->Free(memory);
    return nullptr;
  }
  return ::new (object) CMappedAudio(mPool, memory, len);
}

bool CAllocatorLayerMappedAudio::FreeMappedMemory(IMappedMemory* memory) {
  if (memory->IsType(IMappedMemory::kMT_Audio)) {
    return FreeMappedAudio(memory);
  }
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator->QueryInterface(kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    return mapped->FreeMappedMemory(memory);
  }
  return false;
}

bool CAllocatorLayerMappedAudio::FreeMappedAudio(IMappedMemory* memory) {
  if (mAllocator->Free(memory->Address())) {
    memory->~IMappedMemory();
    return mAllocator->Free(memory);
  }
  return false;
}

bool CAllocatorLayerMappedAudio::ContainsMappedMemory(const IMappedMemory* memory) const {
  if (memory->IsType(IMappedMemory::kMT_Audio)) {
    return ContainsMappedAudio(memory);
  }
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator->QueryInterface(kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    return mapped->ContainsMappedMemory(memory);
  }
  return false;
}

bool CAllocatorLayerMappedAudio::ContainsMappedAudio(const IMappedMemory* memory) const {
  return mAllocator->Contains(memory->GetAddress());
}

IAllocator::SDebugInfo CAllocatorLayerMappedAudio::GetDebugInfoMappedMemory(const IMappedMemory* memory) const {
  if (memory->IsType(IMappedMemory::kMT_Audio)) {
    return GetDebugInfoMappedAudio(memory);
  }
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator->QueryInterface(kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    return mapped->GetDebugInfoMappedMemory(memory);
  }
  return SDebugInfo();
}

IAllocator::SDebugInfo CAllocatorLayerMappedAudio::GetDebugInfoMappedAudio(const IMappedMemory* memory) const {
  return mAllocator->GetDebugInfo(memory->GetAddress());
}

CAllocatorLayerMappedAudioHelper::CAllocatorLayerMappedAudioHelper(CAllocatorHelper* next) : CAllocatorHelper(next) {}

void CAllocatorLayerMappedAudioHelper::Alloc(size_t len, size_t align, uint hint, uint type) {
  CAllocatorHelper::Alloc(len, align, hint, type);
  if (type == IMappedMemory::kMT_Audio) {
    CAllocatorHelper::Alloc(sizeof(CMappedAudio), alignof(CMappedAudio), hint, type);
  }
}

size_t CAllocatorLayerMappedAudioHelper::CalcHeapSize(size_t len, size_t align) const {
  const size_t alignment = CAudioMemoryPool::GetAlignment();
  len = (len + alignment - 1) & -alignment;
  const size_t granularity = CAudioMemoryPool::GetGranularity();
  align = (align + granularity - 1) & -granularity;
  return CAllocatorHelper::CalcHeapSize(len, align);
}

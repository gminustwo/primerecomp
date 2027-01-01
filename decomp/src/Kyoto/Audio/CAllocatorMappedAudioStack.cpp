#include "Kyoto/Audio/CAllocatorMappedAudioStack.hpp"

#include "Kyoto/Alloc/CMemorySys.hpp"

CAllocatorMappedAudioStack::CAllocatorMappedAudioStack(void* memory, size_t len, ETrackDebugInfo)
: mLayer(memory, len), mStack(mLayer.Memory(), mLayer.GetMemorySize()) {
  CMemorySys::GetDebugLayers(); // nothing comes of it here
  CAllocatorLayer& layer = mLayer;
  mAllocator = layer.Link(&mStack, CAllocatorLayer::kLOLA_No);
  mMemory = memory;
  mSize = len;
}

CAllocatorMappedAudioStack::~CAllocatorMappedAudioStack() {
  CAllocatorLayer* layer = static_cast< CAllocatorLayer* >(mAllocator);
  IAllocator* linked = layer->GetLinked();
  layer->Link(nullptr, CAllocatorLayer::kLOLA_No);
  mAllocator = linked;
}

void* CAllocatorMappedAudioStack::Alloc(size_t len, size_t align, EHint hint, EScope scope, SDebugInfo* info) {
  return mAllocator->Alloc(len, align, hint, scope, info);
}

bool CAllocatorMappedAudioStack::Free(void* ptr) {
  return mAllocator->Free(ptr);
}

bool CAllocatorMappedAudioStack::Contains(const void* ptr) const {
  return mAllocator->Contains(ptr);
}

size_t CAllocatorMappedAudioStack::GetSize(const void* ptr) const {
  return mAllocator->GetSize(ptr);
}

IAllocator::SDebugInfo CAllocatorMappedAudioStack::GetDebugInfo(const void* ptr) const {
  return mAllocator->GetDebugInfo(ptr);
}

void* CAllocatorMappedAudioStack::Resize(const void* ptr, size_t len, EPosition position) {
  return mAllocator->Resize(ptr, len, position);
}

bool CAllocatorMappedAudioStack::ReleaseAll() {
  return mAllocator->ReleaseAll();
}

bool CAllocatorMappedAudioStack::QueryInterface(EInterfaceId id, void** out) {
  if (id == kIID_Enumerate) {
    *out = static_cast< IAllocatorEnumerate* >(this);
    return true;
  }
  if (id == kIID_MappedMemory) {
    *out = static_cast< IAllocatorMappedMemory* >(this);
    return true;
  }
  return mAllocator->QueryInterface(id, out);
}

void CAllocatorMappedAudioStack::Think(float dt) { mAllocator->Think(dt); }

IMappedMemory* CAllocatorMappedAudioStack::AllocMappedMemory(size_t len, size_t align, EHint hint, IMappedMemory::EType type,
                                                             SDebugInfo* info) {
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator->QueryInterface(kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    return mapped->AllocMappedMemory(len, align, hint, type, info);
  }
  return nullptr;
}

bool CAllocatorMappedAudioStack::FreeMappedMemory(IMappedMemory* memory) {
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator->QueryInterface(kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    return mapped->FreeMappedMemory(memory);
  }
  return false;
}

bool CAllocatorMappedAudioStack::ContainsMappedMemory(const IMappedMemory* memory) const {
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator->QueryInterface(kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    return mapped->ContainsMappedMemory(memory);
  }
  return false;
}

IAllocator::SDebugInfo CAllocatorMappedAudioStack::GetDebugInfoMappedMemory(const IMappedMemory* memory) const {
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator->QueryInterface(kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    return mapped->GetDebugInfoMappedMemory(memory);
  }
  return SDebugInfo();
}

void CAllocatorMappedAudioStack::SetNoLeak(const void* ptr) const {
  IAllocatorEnumerate* enumerate = nullptr;
  if (mAllocator->QueryInterface(kIID_Enumerate, reinterpret_cast< void** >(&enumerate))) {
    enumerate->SetNoLeak(ptr);
  }
}

void CAllocatorMappedAudioStack::ClrNoLeak(const void* ptr) const {
  IAllocatorEnumerate* enumerate = nullptr;
  if (mAllocator->QueryInterface(kIID_Enumerate, reinterpret_cast< void** >(&enumerate))) {
    enumerate->ClrNoLeak(ptr);
  }
}

bool CAllocatorMappedAudioStack::GetNoLeak(const void* ptr) const {
  IAllocatorEnumerate* enumerate = nullptr;
  if (mAllocator->QueryInterface(kIID_Enumerate, reinterpret_cast< void** >(&enumerate))) {
    return enumerate->GetNoLeak(ptr);
  }
  return true;
}

IAllocatorEnumerate::SAllocInfo CAllocatorMappedAudioStack::GetAllocInfo(const void* ptr) const {
  IAllocatorEnumerate* enumerate = nullptr;
  if (mAllocator->QueryInterface(kIID_Enumerate, reinterpret_cast< void** >(&enumerate))) {
    return enumerate->GetAllocInfo(ptr);
  }
  return SAllocInfo();
}

int CAllocatorMappedAudioStack::EnumAllocations(FEnumCallback callback, const void* context, bool flag) const {
  IAllocatorEnumerate* enumerate = nullptr;
  if (mAllocator->QueryInterface(kIID_Enumerate, reinterpret_cast< void** >(&enumerate))) {
    return enumerate->EnumAllocations(callback, context, flag);
  }
  return 0;
}

CAllocatorMappedAudioStackHelper::CAllocatorMappedAudioStackHelper() : mLayer(&mStack), mHelper(&mLayer) {}

void CAllocatorMappedAudioStackHelper::Alloc(size_t len, size_t align, uint hint, uint type) {
  mHelper->Alloc(len, align, hint, type);
}

size_t CAllocatorMappedAudioStackHelper::CalcHeapSize(size_t len, size_t align) const {
  return mHelper->CalcHeapSize(len, align);
}

#include "Kyoto/Alloc/CAllocatorLayer.hpp"

void* CAllocatorLayer::Alloc(size_t len, size_t align, EHint hint, EScope scope,
                             SDebugInfo* info) {
  return mAllocator->Alloc(len, align, hint, scope, info);
}

bool CAllocatorLayer::Free(void* ptr) { return mAllocator->Free(ptr); }

bool CAllocatorLayer::Contains(const void* ptr) const { return mAllocator->Contains(ptr); }

size_t CAllocatorLayer::GetSize(const void* ptr) const { return mAllocator->GetSize(ptr); }

IAllocator::SDebugInfo CAllocatorLayer::GetDebugInfo(const void* ptr) const {
  return mAllocator->GetDebugInfo(ptr);
}

void* CAllocatorLayer::Resize(const void* ptr, size_t len, EPosition position) {
  return mAllocator->Resize(ptr, len, position);
}

bool CAllocatorLayer::ReleaseAll() { return mAllocator->ReleaseAll(); }

bool CAllocatorLayer::QueryInterface(EInterfaceId id, void** out) {
  return mAllocator->QueryInterface(id, out);
}

void CAllocatorLayer::Think(float dt) { mAllocator->Think(dt); }

IAllocator::IMapped* CAllocatorLayer::AllocMapped(size_t len, size_t align, EHint hint,
                                                  EScope scope, size_t tagLen) {
  return mAllocator->AllocMapped(len, align, hint, scope, tagLen);
}

bool CAllocatorLayer::FreeMapped(IMapped* mapped) { return mAllocator->FreeMapped(mapped); }

void* CAllocatorLayer::GetMappedMemAddr(const IMapped* mapped) const {
  return mAllocator->GetMappedMemAddr(mapped);
}

size_t CAllocatorLayer::GetMappedMemSize(const IMapped* mapped) const {
  return mAllocator->GetMappedMemSize(mapped);
}

void* CAllocatorLayer::GetMappedTagAddr(const IMapped* mapped) const {
  return mAllocator->GetMappedTagAddr(mapped);
}

size_t CAllocatorLayer::GetMappedTagSize(const IMapped* mapped) const {
  return mAllocator->GetMappedTagSize(mapped);
}

bool CAllocatorLayer::Initialize() { return mAllocator->Initialize(); }

void CAllocatorLayer::Startup() { mAllocator->Startup(); }

void CAllocatorLayer::Shutdown() { mAllocator->Shutdown(); }

bool CAllocatorLayer::CreateNestedHeap(void* ptr, uint len) {
  return mAllocator->CreateNestedHeap(ptr, len);
}

bool CAllocatorLayer::CanDestroyNestedHeap() { return mAllocator->CanDestroyNestedHeap(); }

bool CAllocatorLayer::DestroyNestedHeap() { return mAllocator->DestroyNestedHeap(); }

IAllocator* CAllocatorLayer::Link(IAllocator* allocator, ELayerOwnsLinkedAllocator owns) {
  mAllocator = allocator;
  mOwns = owns;
  return this;
}

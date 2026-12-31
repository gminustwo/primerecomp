#include "Kyoto/Alloc/CAllocatorBase.hpp"

bool CAllocatorBase::Initialize() {
  mInitialized = true;
  return true;
}

void CAllocatorBase::Startup() {}

void CAllocatorBase::Shutdown() { mInitialized = false; }

IAllocator::SDebugInfo CAllocatorBase::GetDebugInfo(const void*) const { return SDebugInfo(); }

void* CAllocatorBase::Resize(const void*, size_t, EPosition) { return nullptr; }

void CAllocatorBase::Think(float) {}

bool CAllocatorBase::CreateNestedHeap(void*, uint) { return false; }

bool CAllocatorBase::CanDestroyNestedHeap() { return false; }

bool CAllocatorBase::DestroyNestedHeap() { return false; }

IAllocator::IMapped* CAllocatorBase::AllocMapped(size_t, size_t, EHint, EScope, size_t) {
  return nullptr;
}

bool CAllocatorBase::FreeMapped(IMapped*) { return false; }

void* CAllocatorBase::GetMappedMemAddr(const IMapped*) const { return nullptr; }

size_t CAllocatorBase::GetMappedMemSize(const IMapped*) const { return 0; }

void* CAllocatorBase::GetMappedTagAddr(const IMapped*) const { return nullptr; }

size_t CAllocatorBase::GetMappedTagSize(const IMapped*) const { return 0; }

#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "types.h"

// The parts of IAllocator most allocators don't support.
class CAllocatorBase : public IAllocator {
public:
  inline CAllocatorBase() : mInitialized(false) {}

  bool Initialize() override;
  void Startup() override;
  void Shutdown() override;
  SDebugInfo GetDebugInfo(const void* ptr) const override;
  void* Resize(const void* ptr, size_t len, EPosition position) override;
  void Think(float dt) override;
  bool CreateNestedHeap(void* ptr, uint len) override;
  bool CanDestroyNestedHeap() override;
  bool DestroyNestedHeap() override;
  IMapped* AllocMapped(size_t len, size_t align, EHint hint, EScope scope, size_t tagLen) override;
  bool FreeMapped(IMapped* mapped) override;
  void* GetMappedMemAddr(const IMapped* mapped) const override;
  size_t GetMappedMemSize(const IMapped* mapped) const override;
  void* GetMappedTagAddr(const IMapped* mapped) const override;
  size_t GetMappedTagSize(const IMapped* mapped) const override;

protected:
  bool mInitialized;
};
CHECK_SIZEOF(CAllocatorBase, 0x10);

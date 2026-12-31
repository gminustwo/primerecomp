#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "types.h"

// Hands everything to another allocator. Derived layers add something on the way.
class CAllocatorLayer : public IAllocator {
public:
  enum ELayerOwnsLinkedAllocator { kLOLA_No = 0, kLOLA_Yes = 1 };

  inline CAllocatorLayer() : mAllocator(nullptr), mOwns(kLOLA_No) {}
  ~CAllocatorLayer() override {
    if (mOwns == kLOLA_Yes) {
      delete mAllocator;
    }
  }

  bool Initialize() override;
  void Startup() override;
  void Shutdown() override;
  void* Alloc(size_t len, size_t align, EHint hint, EScope scope, SDebugInfo* info) override;
  bool Free(void* ptr) override;
  bool Contains(const void* ptr) const override;
  size_t GetSize(const void* ptr) const override;
  SDebugInfo GetDebugInfo(const void* ptr) const override;
  void* Resize(const void* ptr, size_t len, EPosition position) override;
  bool ReleaseAll() override;
  bool QueryInterface(EInterfaceId id, void** out) override;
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
  virtual IAllocator* Link(IAllocator* allocator, ELayerOwnsLinkedAllocator owns); // returns this
  inline IAllocator* GetLinked() const { return mAllocator; }

protected:
  IAllocator* mAllocator;
  ELayerOwnsLinkedAllocator mOwns;
};
CHECK_SIZEOF(CAllocatorLayer, 0x18);

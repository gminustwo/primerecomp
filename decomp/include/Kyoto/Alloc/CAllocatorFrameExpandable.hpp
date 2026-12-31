#pragma once

#include "Kyoto/Alloc/CAllocatorBase.hpp"
#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "types.h"

// One stack that grows down in a block at the end of another allocator's memory. The block grows and shrinks with it.
class CAllocatorFrameExpandable : public CAllocatorBase, public IAllocatorFrame {
public:
  // How far it is from an allocation to the one before it.
  typedef ulong (*FSizeCallback)(const void* ptr, const void* context);

  CAllocatorFrameExpandable(ulong alignment, ulong granularity, FSizeCallback callback,
                            const void* context);
  ~CAllocatorFrameExpandable() override;

  size_t GetMemorySize() const;
  const void* GetMemoryBegin() const;
  const void* GetMemoryEnd() const;
  bool HasAllocations() const;
  size_t GetUsableSize() const;
  CAllocatorFrameExpandable* Link(IAllocator* allocator);

  void* Alloc(size_t len, size_t align, EHint hint, EScope scope, SDebugInfo* info) override;
  bool Free(void* ptr) override;
  bool Contains(const void* ptr) const override;
  size_t GetSize(const void* ptr) const override; // always 0
  bool ReleaseAll() override;
  bool QueryInterface(EInterfaceId id, void** out) override;

  bool ContainsLower(const void* ptr) const override;
  void* GetTopLower() const override;
  void* GetBottomLower() const override;
  size_t GetCountLower() const override;
  bool ContainsUpper(const void* ptr) const override;
  void* GetTopUpper() const override;
  void* GetBottomUpper() const override;
  size_t GetCountUpper() const override;

private:
  void* AllocUpper(size_t len, size_t align);
  bool Expand(size_t len, size_t align);
  bool FreeUpper(void* ptr);
  void Collapse();

  size_t mAlignment; // of the block
  size_t mGranularity;
  FSizeCallback mSizeCallback;
  const void* mContext;
  IAllocator* mAllocator;
  uchar* mMemory;
  size_t mSize;
  uchar* mTop; // the newest allocation
  size_t mCount;
};
CHECK_SIZEOF(CAllocatorFrameExpandable, 0x60);

#pragma once

#include "Kyoto/Alloc/CAllocatorBase.hpp"
#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "types.h"

struct SAllocatorNode {
  SAllocatorNode(IAllocator* allocator);

  SAllocatorNode* mPrev;
  SAllocatorNode* mNext;
  IAllocator* mAllocator;
};
CHECK_SIZEOF(SAllocatorNode, 0x18);

// Several allocators that work as one: allocating tries each, everything else goes to the owner.
class CAllocatorList : public CAllocatorBase,
                       public IAllocatorMappedMemory,
                       public IAllocatorExpandable,
                       public IAllocatorHeapMetrics,
                       public IAllocatorContext,
                       public IAllocatorEnumerate,
                       public IAllocatorStatistics {
public:
  CAllocatorList(const char* name = nullptr);
  ~CAllocatorList() override;

  void PushBack(SAllocatorNode& node);
  SAllocatorNode* PopFront();
  bool Remove(SAllocatorNode& node);
  SAllocatorNode* RemoveIf(bool (*predicate)(const IAllocator*, void*), void* context);
  bool Contains(const SAllocatorNode& node) const;
  int GetCount() const;
  bool IsEmpty() const;
  IAllocator* GetAllocator(uint index) const;
  bool Traverse(bool (*visit)(const IAllocator*, void*), void* context) const;
  bool RTraverse(bool (*visit)(const IAllocator*, void*), void* context) const;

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

  IMappedMemory* AllocMappedMemory(size_t len, size_t align, EHint hint, IMappedMemory::EType type,
                                   SDebugInfo* info) override;
  bool FreeMappedMemory(IMappedMemory* memory) override;
  bool ContainsMappedMemory(const IMappedMemory* memory) const override;
  SDebugInfo GetDebugInfoMappedMemory(const IMappedMemory* memory) const override;

  bool Expand(void* ptr, size_t len) override;
  void* Contract(size_t* len) override;
  bool HasExpansions() const override;

  int GetNumHeaps() const override;
  char* GetHeapName(int heap, void* buf, size_t len) const override;
  SHeapMetrics GetHeapMetrics(int heap, EHeapMetricsFlags flags) const override;
  int GetHeapIndex(const void* ptr) const override;

  uint GetCategoryCount(ECategory category) const override;
  size_t GetCategorySize(ECategory category) const override;
  uint GetHeapCategoryCount(int heap, ECategory category) const override;
  size_t GetHeapCategorySize(int heap, ECategory category) const override;

  void SetNoLeak(const void* ptr) const override;
  void ClrNoLeak(const void* ptr) const override;
  bool GetNoLeak(const void* ptr) const override;
  SAllocInfo GetAllocInfo(const void* ptr) const override;
  int EnumAllocations(FEnumCallback callback, const void* context, bool) const override;

  void NamedEvent(const char* name) override;
  void DumpStatistics(FPrintCallback print, const void* context, uint flags) const override;
  void FlushLogs() override;

private:
  inline void Unlink(SAllocatorNode& node) {
    if (mHead == &node) {
      mHead = node.mNext;
    }
    if (mTail == &node) {
      mTail = node.mPrev;
    }
    --mCount;
    if (node.mPrev != nullptr) {
      node.mPrev->mNext = node.mNext;
    }
    if (node.mNext != nullptr) {
      node.mNext->mPrev = node.mPrev;
    }
    node.mPrev = nullptr;
    node.mNext = nullptr;
  }

  const char* mName;
  SAllocatorNode* mHead;
  SAllocatorNode* mTail;
  size_t mCount;
};
CHECK_SIZEOF(CAllocatorList, 0x60);

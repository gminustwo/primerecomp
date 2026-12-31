#pragma once

#include "Kyoto/Alloc/CAllocatorBase.hpp"
#include "Kyoto/Alloc/CMemoryAllocatorTable.hpp"
#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "rstl/enum_bit_field.hpp"
#include "types.h"

// The game's allocator: a default heap, a pooled one for small blocks and a nested one, all in the memory the console
// gives the game at the start.
class CGameAllocator : public CAllocatorBase,
                       public IAllocatorFailure,
                       public IAllocatorMetrics,
                       public IAllocatorHeapMetrics,
                       public IAllocatorContext,
                       public IAllocatorEnumerate,
                       public IAllocatorStatistics {
public:
  enum ELayer { // guesses, from what the heaps' creation does with them
    kLA_Lock = 0,
    kLA_BusyLock = 1, // wait for it without sleeping
    kLA_NoLock = 2,
    kLA_All = 16,
  };
  typedef rstl::enum_bit_field< ELayer, short, kLA_All > CLayers;

  // Which heap each megabyte belongs to.
  class CHeapTable {
  public:
    CHeapTable();

    bool Initialize();
    void Shutdown();
    bool Set(const void* ptr, size_t len, EHeap heap);
    EHeap Get(const void* ptr) const;

    inline bool InitializeInline();
    inline void ShutdownInline();
    inline bool SetInline(const void* ptr, size_t len, EHeap heap);
    inline EHeap GetInline(const void* ptr) const;

  private:
    uchar* mHeaps;
  };

  CGameAllocator(const char* name, CLayers layers);
  ~CGameAllocator() override;

  bool Initialize() override;
  void Startup() override;
  void Shutdown() override;
  void* Alloc(size_t len, size_t align, EHint hint, EScope scope, SDebugInfo* info) override;
  bool Free(void* ptr) override;
  bool Contains(const void* ptr) const override;
  size_t GetSize(const void* ptr) const override;
  SDebugInfo GetDebugInfo(const void* ptr) const override;
  bool ReleaseAll() override;
  bool QueryInterface(EInterfaceId id, void** out) override;
  bool CreateNestedHeap(void* ptr, uint len) override;
  bool CanDestroyNestedHeap() override;
  bool DestroyNestedHeap() override;

  void SetOutOfMemoryCallback(FOutOfMemoryCallback callback, void* context) override;
  SMetrics GetMetrics() const override;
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

  // For the memory of allocators inside this one's.
  bool RegisterAllocator(const IAllocator* allocator, const void* ptr, size_t len);
  bool UnregisterAllocator(const IAllocator* allocator, const void* ptr, size_t len);
  IAllocator* FindAllocator(const void* ptr) const;

  // One for each heap, null for one that isn't there.
  IAllocator* Allocator(const void* ptr) const;
  const IAllocator* GetAllocator(const void* ptr) const;
  EHeap GetHeap(const void* ptr) const;
  EHeap GetDesiredHeap(size_t len, size_t align, EHint hint) const;

private:
  bool CreateDefaultHeap();
  bool CreateDebugHeap();
  bool CreatePooledHeap();
  bool CreateNestedHeap();
  bool ExpandDefaultHeap(size_t len);
  bool ExpandDebugHeap(size_t len);
  bool ExpandPooledHeap(size_t len);
  bool CollapseDefaultHeap();
  bool CollapseDebugHeap();
  bool CollapsePooledHeap();
  void DestroyHeap(IAllocator* heap);

  bool SetHeapTable(const void* ptr, size_t len, EHeap heap);
  void ClearHeapTable(const void* ptr, size_t len);

  const char* mName;
  CLayers mLayers;
  IAllocator* mAllocators[kHE_Count];
  IAllocatorFailure::FOutOfMemoryCallback mOutOfMemoryCallback;
  void* mOutOfMemoryContext;
  bool mOutOfMemory; // while the callback works
  CHeapTable mHeapTable;
  CMemoryAllocatorTable mAllocatorTable;
};
CHECK_SIZEOF(CGameAllocator, 0xb0);

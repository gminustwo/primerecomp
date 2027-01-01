#pragma once

#include "Kyoto/Alloc/CAllocatorBase.hpp"
#include "Kyoto/Alloc/CSmallBlockAllocator.hpp"
#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "types.h"

// For blocks of up to 4 KB.
class CGameAllocatorSmall : public CAllocatorBase,
                            public IAllocatorExpandable,
                            public IAllocatorHeapMetrics,
                            public IAllocatorEnumerate,
                            public IAllocatorStatistics {
public:
  // What was allocated by whom, for one piece of memory. The game doesn't use it.
  class CDebugData {
  public:
    CDebugData(CDebugData* next, void* ptr, size_t len, uint numSheets, IAllocator* allocator);

    // Both return the list's new first.
    static CDebugData* New(CDebugData* list, void* ptr, size_t len, uint numSheets,
                           IAllocator* allocator);
    static CDebugData* Delete(CDebugData* list, void* ptr, size_t len, IAllocator* allocator);
    static CDebugData* Find(CDebugData* list, const void* ptr);

    void SetDebugInfo(uint sheet, uint block, uint alloc, uint numAllocs, const SDebugInfo* info,
                      IAllocator* allocator);
    SDebugInfo GetDebugInfo(uint sheet, uint block, uint alloc) const;

  private:
    struct SBlock {
      inline void Free(IAllocator* allocator) {
        if (mInfos != nullptr) {
          if (allocator != nullptr) {
            allocator->Free(mInfos);
          }
          mInfos = nullptr;
          mNumInfos = 0;
        }
      }

      SDebugInfo* mInfos;
      uint mNumInfos;
    };
    struct SSheet {
      SBlock mBlocks[256];
    };

    CDebugData* mNext;
    uchar* mStart;
    uchar* mEnd;
    SSheet* mSheets;
    uint mNumSheets;
  };

  CGameAllocatorSmall(const void* begin, const void* end, const char* name,
                      IAllocator* debugAllocator);
  ~CGameAllocatorSmall() override;

  static size_t GetLargestPossibleSize();
  static size_t GetLargestPossibleAlignment();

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

  bool Expand(void* ptr, size_t len) override;
  void* Contract(size_t* len) override;
  bool HasExpansions() const override;

  int GetNumHeaps() const override;
  char* GetHeapName(int heap, void* buf, size_t len) const override;
  SHeapMetrics GetHeapMetrics(int heap, EHeapMetricsFlags flags) const override;
  int GetHeapIndex(const void* ptr) const override;

  void SetNoLeak(const void* ptr) const override;
  void ClrNoLeak(const void* ptr) const override;
  bool GetNoLeak(const void* ptr) const override;
  SAllocInfo GetAllocInfo(const void* ptr) const override;
  int EnumAllocations(FEnumCallback callback, const void* context, bool all) const override;

  void NamedEvent(const char* name) override;
  void DumpStatistics(FPrintCallback print, const void* context, uint flags) const override;
  void FlushLogs() override;

private:
  struct SEnumContext {
    FEnumCallback mCallback;
    const void* mContext;
    bool mAll;
    int mHeap;
    CDebugData* mDebugData;
  };
  static uint EnumCallback(const CSmallBlockAllocator::SBlockInfo& block,
                           const CSmallBlockAllocator::SAllocInfo& alloc, void* context);

  void UpdateMetricsAlloc(const void* ptr);
  void UpdateMetricsFree(const void* ptr);

  const char* mName;
  IAllocator* mDebugAllocator;
  CSmallBlockAllocator mAllocator;
  mutable SHeapMetrics mMetrics;
  CDebugData* mDebugData;
};
CHECK_SIZEOF(CGameAllocatorSmall::CDebugData, 0x28);
CHECK_SIZEOF(CGameAllocatorSmall, 0x128);

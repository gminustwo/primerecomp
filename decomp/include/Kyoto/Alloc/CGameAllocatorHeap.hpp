#pragma once

#include "Kyoto/Alloc/CAllocatorBase.hpp"
#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "types.h"

// One piece of memory cut into blocks. The free ones are in lists by the power of two of their size. This is the
// GameCube games' CGameAllocator with 64-bit pointers.
class CGameAllocatorHeap : public CAllocatorBase,
                           public IAllocatorExpandable,
                           public IAllocatorHeapMetrics,
                           public IAllocatorEnumerate,
                           public IAllocatorStatistics {
public:
  // In front of each block.
  struct SGameMemInfo {
    enum EFlag { // in the lower bits of mPrev
      kGMI_Allocated = 1,
      kGMI_End = 2,
      kGMI_Aligned = 4, // a second one inside a block: mPrev is where the block's memory begins
      kGMI_Mask = 7,
    };

    inline SGameMemInfo(ulong prev, SGameMemInfo* next)
    : mPrev(prev), mNext(next), mPrevFree(nullptr), mNextFree(nullptr) {}

    inline SGameMemInfo* GetPrev() const {
      return reinterpret_cast< SGameMemInfo* >(mPrev & ~ulong(kGMI_Mask));
    }
    inline void SetPrev(const void* prev) {
      mPrev = (mPrev & kGMI_Mask) | reinterpret_cast< ulong >(prev);
    }
    inline bool IsAllocated() const { return mPrev & kGMI_Allocated; }
    inline bool IsEnd() const { return mPrev & kGMI_End; }
    inline bool IsAligned() const { return mPrev & kGMI_Aligned; }
    inline void* GetMemory() { return reinterpret_cast< uchar* >(this) + kHeaderSize; }
    inline size_t GetLength() const {
      return mNext != nullptr ? reinterpret_cast< const uchar* >(mNext) -
                                    reinterpret_cast< const uchar* >(this) - kHeaderSize
                              : 0;
    }
    static inline SGameMemInfo* FromMemory(const void* ptr) {
      return reinterpret_cast< SGameMemInfo* >(static_cast< uchar* >(const_cast< void* >(ptr)) -
                                               kHeaderSize);
    }

    ulong mPrev;
    SGameMemInfo* mNext;
    SGameMemInfo* mPrevFree; // these two only while it is free: the block's memory begins here
    SGameMemInfo* mNextFree;
  };
  enum { kHeaderSize = 0x10, kNumBins = 20, kLastBin = kNumBins - 1 };

  CGameAllocatorHeap(const char* name);
  ~CGameAllocatorHeap() override;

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

  bool Expand(void* ptr, size_t len) override; // only once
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

  bool HasAllocations() const;
  size_t GetLargestAvailableSize() const;
  void VerifyMemInfo(const SGameMemInfo* info) const;
  void PrintMemInfos() const;

private:
  static uint GetFreeBinEntryForSize(size_t len);

  SGameMemInfo* FindFreeBlockByHint(size_t len, EHint hint);
  SGameMemInfo* FindFreeBlock(size_t len);
  SGameMemInfo* FindFreeBlockFromTopOfHeap(size_t len);
  void AddEntryToFreeList(SGameMemInfo* info);
  void RemoveEntryFromFreeList(SGameMemInfo* info);
  void LinkToFreeList(uint bin, SGameMemInfo* info);
  void UnlinkFromFreeList(uint bin, SGameMemInfo* info);
  size_t FreeNormalAllocation(const void* ptr);
  size_t GetSizeNormalAllocation(const void* ptr) const;
  void UpdateAllocDebugStats(size_t len, size_t blockLen);

  const char* mName;
  uchar* mStart;
  uchar* mEnd;
  SGameMemInfo* mFirst;
  SGameMemInfo* mLast;
  SGameMemInfo* mBins[kNumBins];
  mutable SHeapMetrics mMetrics;
};
CHECK_SIZEOF(CGameAllocatorHeap::SGameMemInfo, 0x20);
CHECK_SIZEOF(CGameAllocatorHeap, 0x180);

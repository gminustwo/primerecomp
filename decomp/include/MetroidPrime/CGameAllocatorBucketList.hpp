#pragma once

#include "Kyoto/Alloc/CAllocatorBase.hpp"
#include "Kyoto/Alloc/CAllocatorList.hpp"
#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "MetroidPrime/NGameMemoryManager.hpp"
#include "types.h"

// Works in some of the game's buckets, and in more memory from the heap when they are full.
class CGameAllocatorBucketList : public CAllocatorBase,
                                 public IAllocatorMappedMemory,
                                 public IAllocatorHeapMetrics,
                                 public IAllocatorContext,
                                 public IAllocatorEnumerate,
                                 public IAllocatorStatistics {
public:
  static const uint skAllBuckets;

  CGameAllocatorBucketList(NGameMemoryManager::EMemoryType type, uint buckets, size_t overflowSize, EHint overflowHint,
                           IAllocator* owner);
  ~CGameAllocatorBucketList() override;

  NGameMemoryManager::EMemoryType GetMemoryType() const;
  uint GetNumBuckets() const;
  uint GetNumBucketsStandard() const;
  uint GetNumBucketsOverflow() const;
  bool HasAllocations() const;
  size_t GetUsableSize() const;
  size_t GetUsableSizeStandard() const;
  size_t GetUsableSizeOverflow() const;
  size_t GetMemorySize() const;
  size_t GetMemorySizeStandard() const;
  size_t GetMemorySizeOverflow() const;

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
  void AddOverflow(size_t len, size_t align);

  CAllocatorList mStandard; // the bucket manager's
  CAllocatorList mOverflow; // from the heap
  size_t mOverflowSize;     // what a new one of those has beyond what it is made for
  EHint mOverflowHint;
  uint mNumAllocations;
  IAllocator* mOwner; // the one that the heap knows, itself if nobody else
};
CHECK_SIZEOF(CGameAllocatorBucketList, 0x110);

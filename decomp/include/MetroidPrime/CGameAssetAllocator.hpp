#pragma once

#include "Kyoto/Alloc/CAllocatorBase.hpp"
#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "Kyoto/Alloc/TAllocatorLock.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "MetroidPrime/CGameAllocatorBucketList.hpp"
#include "MetroidPrime/NGameMemoryManager.hpp"
#include "rstl/enum_bit_field.hpp"
#include "types.h"

// Where an area's resources go: a locked list of buckets.
class CGameAssetAllocator : public CAllocatorBase, public IAllocatorHeapMetrics {
public:
  enum EDebugFlags { kDF_All = 8 }; // nothing asks for them, as in CGameAllocatorStack
  typedef rstl::enum_bit_field< EDebugFlags, signed char, kDF_All > CDebugFlags;

  static const uint skAllBuckets;
  static const CDebugFlags skDefaultDebugFlags;

  CGameAssetAllocator(NGameMemoryManager::EMemoryType type, uint buckets, CDebugFlags flags, const char* name);
  ~CGameAssetAllocator() override;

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

  int GetNumHeaps() const override;
  char* GetHeapName(int heap, void* buf, size_t len) const override;
  SHeapMetrics GetHeapMetrics(int heap, EHeapMetricsFlags flags) const override;
  int GetHeapIndex(const void* ptr) const override;

  inline bool HasAllocations() const { return mBuckets.HasAllocations(); }
  inline const CGameAllocatorBucketList& GetBuckets() const { return mBuckets; } // the name is a guess

private:
  static CDebugFlags GetFlags(CDebugFlags flags);

  CDebugFlags mDebugFlags;
  TAllocatorLock< CLightMutex, CScopedLightMutexLock > mLock;
  CGameAllocatorBucketList mBuckets;
  IAllocator* mAllocator; // the lock, or what is below it
};
CHECK_SIZEOF(CGameAssetAllocator, 0x3f8);

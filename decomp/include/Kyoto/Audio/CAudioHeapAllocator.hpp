#pragma once

#include "Kyoto/Alloc/CAllocatorBase.hpp"
#include "Kyoto/Alloc/CGameAllocatorHeap.hpp"
#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "Kyoto/Audio/CAllocatorLayerMappedAudio.hpp"
#include "Kyoto/Threads/CReaderWriterLock.hpp"
#include "types.h"

// A heap in memory that the audio renderer may read from, for any thread.
class CAudioHeapAllocator final : public CAllocatorBase, public IAllocatorMappedMemory {
public:
  CAudioHeapAllocator(void* memory, size_t len);
  ~CAudioHeapAllocator() override;

  void* Alloc(size_t len, size_t align, EHint hint, EScope scope, SDebugInfo* info) override;
  bool Free(void* ptr) override;
  bool Contains(const void* ptr) const override;
  size_t GetSize(const void* ptr) const override;
  SDebugInfo GetDebugInfo(const void* ptr) const override;
  void* Resize(const void* ptr, size_t len, EPosition position) override;
  bool ReleaseAll() override;
  bool QueryInterface(EInterfaceId id, void** out) override;

  IMappedMemory* AllocMappedMemory(size_t len, size_t align, EHint hint, IMappedMemory::EType type,
                                   SDebugInfo* info) override;
  bool FreeMappedMemory(IMappedMemory* memory) override;
  bool ContainsMappedMemory(const IMappedMemory* memory) const override;
  SDebugInfo GetDebugInfoMappedMemory(const IMappedMemory* memory) const override;

private:
  CAllocatorLayerMappedAudio mLayer;
  CGameAllocatorHeap mHeap;
  IAllocator* mAllocator; // the layer on the heap
  mutable CReaderWriterLock mLock;
};
CHECK_SIZEOF(CAudioHeapAllocator, 0x208);

#pragma once

#include "Kyoto/Alloc/CAllocatorHelper.hpp"
#include "Kyoto/Alloc/CAllocatorLayer.hpp"
#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "Kyoto/Audio/CAudioMemoryPool.hpp"
#include "types.h"

class CMappedAudio;

// Lets an allocator hand out memory that the audio renderer may read from. The allocator has to take all of its memory
// from this layer's pool.
class CAllocatorLayerMappedAudio : public CAllocatorLayer, public IAllocatorMappedMemory {
public:
  CAllocatorLayerMappedAudio(void* memory, size_t len);
  ~CAllocatorLayerMappedAudio() override;

  static size_t GetAlignment();
  static size_t GetGranularity();

  size_t GetMemorySize() const;
  const void* GetMemoryBegin() const;
  const void* GetMemoryEnd() const;
  void* Memory();
  CAudioMemoryPool& Pool();
  const CAudioMemoryPool& GetPool() const;

  bool QueryInterface(EInterfaceId id, void** out) override;

  IMappedMemory* AllocMappedMemory(size_t len, size_t align, EHint hint, IMappedMemory::EType type,
                                   SDebugInfo* info) override;
  bool FreeMappedMemory(IMappedMemory* memory) override;
  bool ContainsMappedMemory(const IMappedMemory* memory) const override;
  SDebugInfo GetDebugInfoMappedMemory(const IMappedMemory* memory) const override;

private:
  CMappedAudio* AllocMappedAudio(size_t len, size_t align, EHint hint, SDebugInfo* info);
  bool FreeMappedAudio(IMappedMemory* memory);
  bool ContainsMappedAudio(const IMappedMemory* memory) const;
  SDebugInfo GetDebugInfoMappedAudio(const IMappedMemory* memory) const;

  CAudioMemoryPool mPool;
};
CHECK_SIZEOF(CAllocatorLayerMappedAudio, 0x38);

class CAllocatorLayerMappedAudioHelper : public CAllocatorHelper {
public:
  CAllocatorLayerMappedAudioHelper(CAllocatorHelper* next);

  void Alloc(size_t len, size_t align, uint hint, uint type) override;
  size_t CalcHeapSize(size_t len, size_t align) const override;
};
CHECK_SIZEOF(CAllocatorLayerMappedAudioHelper, 0x18);

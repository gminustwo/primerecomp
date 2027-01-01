#pragma once

#include "Kyoto/Alloc/CAllocatorHelper.hpp"
#include "Kyoto/Alloc/CAllocatorLayer.hpp"
#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "Kyoto/Graphics/CGraphicsMemoryPool.hpp"
#include "types.h"

// Bits of IMappedMemory's types, by what the layers below do with them.
enum EMappedGraphicsBits {
  kMT_Graphics = 2,
  kMT_Small = 4,
  kMT_Swizzled = 8, // whole pages of the card; the layer for frames has a place of its own for them
  kMT_Packed = 0x10, // there not in whole pages
  kMT_Pages = 0x20,
  kMT_AnyPool = kMT_Packed | kMT_Pages,
};

// The memory of the allocator below is also a pool of the graphics card, so what comes from it can be handed to the card.
class CAllocatorLayerMappedGraphics : public CAllocatorLayer, public IAllocatorMappedMemory {
public:
  CAllocatorLayerMappedGraphics(void* memory, ulong size, IMappedMemory::EType type);
  ~CAllocatorLayerMappedGraphics() override;

  CGraphicsMemoryPool& Pool();
  const CGraphicsMemoryPool& GetPool() const;
  static ulong GetAlignment();
  static ulong GetGranularity();
  ulong GetMemorySize() const;
  const void* GetMemoryBegin() const;
  const void* GetMemoryEnd() const;
  void* Memory();

  bool QueryInterface(EInterfaceId id, void** out) override;
  IMappedMemory* AllocMappedMemory(size_t len, size_t align, EHint hint, IMappedMemory::EType type,
                                   SDebugInfo* info) override;
  bool FreeMappedMemory(IMappedMemory* memory) override;
  bool ContainsMappedMemory(const IMappedMemory* memory) const override;
  SDebugInfo GetDebugInfoMappedMemory(const IMappedMemory* memory) const override;

protected:
  bool HasPool(IMappedMemory::EType type) const;

private:
  IMappedMemory* AllocMappedGraphics(size_t len, size_t align, EHint hint, SDebugInfo* info);
  bool FreeMappedGraphics(IMappedMemory* memory);
  bool ContainsMappedGraphics(const IMappedMemory* memory) const;
  SDebugInfo GetDebugInfoMappedGraphics(const IMappedMemory* memory) const;

  // A CGraphicsMemoryPool. Its room is set to zero first.
  alignas(8) uchar mPool[sizeof(CGraphicsMemoryPool)];
};
CHECK_SIZEOF(CAllocatorLayerMappedGraphics, 0x148);

class CAllocatorLayerMappedGraphicsHelper : public CAllocatorHelper {
public:
  explicit CAllocatorLayerMappedGraphicsHelper(CAllocatorHelper* next);

  void Alloc(size_t len, size_t align, uint hint, uint type) override;
  size_t CalcHeapSize(size_t len, size_t align) const override;
};
CHECK_SIZEOF(CAllocatorLayerMappedGraphicsHelper, 0x18);

#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "types.h"

// What the proxy hands to a CModConSceneNode.
class CModConSceneNodeData : public CRenderSceneNodeData {
public:
  CModConSceneNodeData();

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }
};
CHECK_SIZEOF(CModConSceneNodeData, 0x40);

#pragma once

#include "Kyoto/Alloc/CAllocatorList.hpp"
#include "Kyoto/Alloc/CGameAllocatorStack.hpp"
#include "MetroidPrime/NGameMemoryManager.hpp"
#include "types.h"

// One block of memory that an allocator of the game can take for what an area loads.
class CGameAllocatorBucket : public CGameAllocatorStack, public SAllocatorNode {
public:
  CGameAllocatorBucket(void* memory, size_t len, size_t extra, NGameMemoryManager::EMemoryType type, uint index,
                       CDebugFlags flags);
  ~CGameAllocatorBucket() override;

  inline NGameMemoryManager::EMemoryType GetMemoryType() const { return mType; }
  inline uint GetIndex() const { return mIndex; }
  inline size_t GetExtraSize() const { return mExtraSize; }

private:
  size_t mExtraSize; // what it has beyond the size it was meant to have
  NGameMemoryManager::EMemoryType mType;
  uint mIndex;
};
CHECK_SIZEOF(CGameAllocatorBucket, 0x2c8);

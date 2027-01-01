#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CToken.hpp"
#include "types.h"

class CAudioSoundEffect;
class CObjectId;

// A sound that an effect has started. It stops with it.
class CAudioEventInstanceData {
public:
  CAudioEventInstanceData(const TLockedToken< CAudioSoundEffect >& sound, const CObjectId& area, uint owner);
  ~CAudioEventInstanceData();

  void StopSound();

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(15), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  CAudioHandle mSound;
};
CHECK_SIZEOF(CAudioEventInstanceData, 0x4);

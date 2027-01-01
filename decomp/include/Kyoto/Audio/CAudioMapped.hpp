#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "nn/audio.hpp"
#include "types.h"

// A part of a memory pool.
class CAudioMapped : public IAllocator::IMapped {
public:
  CAudioMapped(uint size, uint offset, nn::audio::MemoryPoolType& pool);

  virtual bool IsContained(const void* begin, const void* end) const;

  void* GetAddress() const;
  void* CopyData(size_t offset, const void* data, size_t len); // returns where to

private:
  nn::audio::MemoryPoolType& mPool;
  uint mOffset;
  uint mSize;
};
CHECK_SIZEOF(CAudioMapped, 0x18);

#pragma once

#include "types.h"

namespace nn {
namespace mem {

class StandardAllocator {
public:
  StandardAllocator();
  void Initialize(void* address, size_t size, bool x);
  void* Allocate(size_t size);
  void* Allocate(size_t size, size_t alignment);
  void* Reallocate(void* memory, size_t size);
  void Free(void* memory);
  size_t GetSizeOf(const void* memory) const;

private:
  ulong x0_[32]; // the game's code doesn't show how large it really is
};

} // namespace mem
} // namespace nn

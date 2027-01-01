#pragma once

#include "nn/mem.hpp"
#include "types.h"

namespace NGraphicsClientUtils_NVN {

struct SNvBlock { // the names of the fields are guesses
  ulong mSize;
  void* mMemory;
};

// The driver's own memory, which it gets with nv_setup. The tools' allocator may be null.
void nv_reserve_mem_block(SNvBlock* block);
void nv_setup(SNvBlock* block, nn::mem::StandardAllocator* devtoolsAllocator);
void nv_shutdown();

} // namespace NGraphicsClientUtils_NVN

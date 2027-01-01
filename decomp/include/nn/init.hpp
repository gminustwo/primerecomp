#pragma once

#include "nn/mem.hpp"
#include "types.h"

namespace nn {
namespace init {

// Gives malloc and its relatives their memory.
void InitializeAllocator(void* address, size_t size);
void InitializeAllocator(void* address, size_t size, bool x);
mem::StandardAllocator* GetAllocator();

namespace detail {
void* DefaultAllocatorForThreadLocal(size_t size, size_t alignment);
void DefaultDeallocatorForThreadLocal(void* memory, size_t size);
} // namespace detail

} // namespace init
} // namespace nn

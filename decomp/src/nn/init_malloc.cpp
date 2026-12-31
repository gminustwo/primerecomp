#include "nn/init.hpp"

extern "C" {
int* __errno_location();
void* memset(void* to, int value, size_t size);
}

inline void* operator new(size_t, void* place) noexcept { return place; }

enum { kOutOfMemory = 12 }; // ENOMEM

namespace {
struct SMemory {
  void* mAddress;
  size_t mSize; // 0 until there is any
  alignas(8) char mAllocator[sizeof(nn::mem::StandardAllocator)];
};
SMemory sMemory;
} // namespace

static inline nn::mem::StandardAllocator* Allocator() {
  return reinterpret_cast< nn::mem::StandardAllocator* >(sMemory.mAllocator);
}

namespace nn {
namespace init {

void InitializeAllocator(void* address, size_t size) {
  new (sMemory.mAllocator) mem::StandardAllocator;
  Allocator()->Initialize(address, size, false);
  sMemory.mAddress = address;
  sMemory.mSize = size;
}

void InitializeAllocator(void* address, size_t size, bool x) {
  new (sMemory.mAllocator) mem::StandardAllocator;
  Allocator()->Initialize(address, size, x);
  sMemory.mAddress = address;
  sMemory.mSize = size;
}

mem::StandardAllocator* GetAllocator() { return Allocator(); }

namespace detail {

void* DefaultAllocatorForThreadLocal(size_t size, size_t alignment) {
  if (sMemory.mSize == 0) {
    return nullptr;
  }
  return Allocator()->Allocate(size, alignment);
}

void DefaultDeallocatorForThreadLocal(void* memory, size_t) {
  if (memory != nullptr) {
    Allocator()->Free(memory);
  }
}

} // namespace detail
} // namespace init
} // namespace nn

extern "C" {

void* malloc(size_t size) {
  void* memory = nullptr;
  if (sMemory.mSize != 0) {
    memory = Allocator()->Allocate(size);
  }
  if (memory == nullptr) {
    *__errno_location() = kOutOfMemory;
  }
  return memory;
}

void free(void* memory) {
  if (memory != nullptr) {
    Allocator()->Free(memory);
  }
}

void* calloc(size_t count, size_t size) {
  size *= count;
  void* memory = malloc(size);
  if (memory != nullptr) {
    memset(memory, 0, size);
  } else {
    *__errno_location() = kOutOfMemory;
  }
  return memory;
}

void* realloc(void* memory, size_t size) {
  void* now = nullptr;
  if (sMemory.mSize != 0) {
    now = Allocator()->Reallocate(memory, size);
  }
  if (now == nullptr) {
    *__errno_location() = kOutOfMemory;
  }
  return now;
}

void* aligned_alloc(size_t alignment, size_t size) {
  void* memory = nullptr;
  if (sMemory.mSize != 0) {
    memory = Allocator()->Allocate(size, alignment);
  }
  if (memory == nullptr) {
    *__errno_location() = kOutOfMemory;
  }
  return memory;
}

size_t malloc_usable_size(void* memory) {
  if (memory == nullptr) {
    return 0;
  }
  return Allocator()->GetSizeOf(memory);
}
}

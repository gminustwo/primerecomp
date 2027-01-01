#include "rstl/new.hpp"

#include "Kyoto/Alloc/CMemory.hpp"

// What <new> would have.
namespace std {
struct nothrow_t {};
typedef void (*new_handler)();
new_handler get_new_handler() noexcept;
} // namespace std

static inline void* Allocate(size_t size) {
  return CMemory::Alloc(size, IAllocator::kHI_None, IAllocator::kSC_None, 8, "NA", nullptr);
}

static inline void* AllocateOrAsk(size_t size) {
  for (;;) {
    if (void* block = Allocate(size)) {
      return block;
    }
    const std::new_handler handler = std::get_new_handler();
    if (handler == nullptr) {
      return nullptr;
    }
    handler();
  }
}

void* operator new(size_t size) { return AllocateOrAsk(size); }

void operator delete(void* ptr) noexcept { CMemory::Free(ptr); }

void operator delete(void* ptr, size_t) noexcept { CMemory::Free(ptr); }

void* operator new[](size_t size) { return AllocateOrAsk(size); }

void operator delete[](void* ptr) noexcept { CMemory::Free(ptr); }

void operator delete[](void* ptr, size_t) noexcept { CMemory::Free(ptr); }

void* operator new(size_t size, const std::nothrow_t&) noexcept { return Allocate(size); }

void operator delete(void* ptr, const std::nothrow_t&) noexcept { CMemory::Free(ptr); }

void* operator new[](size_t size, const std::nothrow_t&) noexcept { return Allocate(size); }

void operator delete[](void* ptr, const std::nothrow_t&) noexcept { CMemory::Free(ptr); }

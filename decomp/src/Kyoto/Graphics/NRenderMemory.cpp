#include "Kyoto/Graphics/NRenderMemory.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Threads/CConcurrentSlotReservation.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"

namespace NRenderMemory {

static const uint skPageCount = 32;
static const ulong skPageSize = 0x10000;

namespace {
struct SPages {
  inline SPages() : mSlots(skPageCount) {}

  rstl::single_ptr< uchar > mMemory;
  CConcurrentSlotReservation mSlots;
};
} // namespace

static rstl::optional_object< SPages > sPages;

void initialize() {
  sPages.emplace();
  sPages->mSlots.FreeAllSlots();
  sPages->mMemory.reset(static_cast< uchar* >(CMemory::Alloc(skPageCount * skPageSize, IAllocator::EHint(3),
                                                             IAllocator::EScope(1), 0x200, "NA", nullptr)));
}

void shutdown() { sPages.clear(); }

void* alloc_page() {
  uint slot = 0;
  if (!sPages->mSlots.ReserveSlot(slot)) {
    return nullptr;
  }
  return sPages->mMemory.get() + slot * uint(skPageSize);
}

void free_page(void* page) {
  sPages->mSlots.FreeSlot(uint(ulong(static_cast< uchar* >(page) - sPages->mMemory.get()) / skPageSize));
}

bool owns_page(void* page) {
  const uchar* const memory = sPages->mMemory.get();
  return page >= memory && page < memory + skPageCount * skPageSize;
}

void* alloc_mem(ulong size) {
  if (size == 0) {
    return nullptr;
  }
  if (size <= skPageSize) {
    void* const page = alloc_page();
    if (page != nullptr && sPages->mMemory.get() != nullptr) {
      return page;
    }
  }
  return CMemory::Alloc(size, IAllocator::EHint(0), IAllocator::EScope(1), 8, "NA", "uint8");
}

void free_mem(void* ptr) {
  if (owns_page(ptr)) {
    free_page(ptr);
  } else {
    CMemory::Free(ptr);
  }
}

ulong max_size() { return 1ul << 63; }

} // namespace NRenderMemory

#include "Kyoto/Alloc/NPowerBlock.hpp"

namespace NPowerBlock {

CPool::CPool() : mHead(kNone) {}

void* CPool::Alloc(const void* base) { return AllocInline(base); }

void CPool::Free(const void* base, void* ptr) { FreeInline(base, ptr); }

void CPool::ReleaseAll() { ReleaseAllInline(); }

ushort CPool::Enumerate(const void* base, ushort (*callback)(const void*, const void*, void*),
                        void* context) const {
  ushort result = 0;
  for (uint place = mHead; place != kNone;) {
    const uchar* ptr = static_cast< const uchar* >(base) + place;
    result += callback(base, ptr, context);
    place = *reinterpret_cast< const uint* >(ptr);
  }
  return result;
}

template class TAllocator< 12, TRangeMap< 3, 12 > >;

typedef TAllocator< 12, TRangeMap< 3, 12 > > TSmallAllocator;
CHECK_SIZEOF(TSmallAllocator, 0x38);
CHECK_SIZEOF(TSmallAllocator::CSheet, 0x10);

} // namespace NPowerBlock

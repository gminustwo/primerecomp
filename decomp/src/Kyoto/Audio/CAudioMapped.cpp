#include "Kyoto/Audio/CAudioMapped.hpp"

CAudioMapped::CAudioMapped(uint size, uint offset, nn::audio::MemoryPoolType& pool)
: mPool(pool), mOffset(offset), mSize(size) {}

void* CAudioMapped::GetAddress() const {
  return static_cast< uchar* >(nn::audio::GetMemoryPoolAddress(&mPool)) + mOffset;
}

void* CAudioMapped::CopyData(size_t offset, const void* data, size_t len) {
  void* to = static_cast< uchar* >(GetAddress()) + offset;
  nn::audio::CopyMemoryPoolData(&mPool, to, data, len);
  return to;
}

// What the game does: the first check is the wrong way around.
bool CAudioMapped::IsContained(const void* begin, const void* end) const {
  const uchar* address = static_cast< const uchar* >(GetAddress());
  return address >= begin && address + mSize <= end;
}

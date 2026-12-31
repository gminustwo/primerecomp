#include "Kyoto/Alloc/CMappedGraphics.hpp"

CMappedGraphics::CMappedGraphics(CGraphicsMemoryPool& pool, void* ptr, ulong size)
: mPool(pool)
, mOffset(uint(ulong(ptr)) - uint(ulong(pool.GetMemoryBegin())))
, mSize(uint(size)) {}

CMappedGraphics::~CMappedGraphics() {}

void CMappedGraphics::Flush(ulong offset, ulong size) { mPool.Flush(mOffset + offset, size); }

void CMappedGraphics::Invalidate(ulong offset, ulong size) {
  mPool.Invalidate(mOffset + offset, size);
}

bool CMappedGraphics::Contains(const void* ptr) const {
  const uchar* begin = static_cast< const uchar* >(mPool.GetMemoryBegin()) + mOffset;
  return begin <= ptr && begin + mSize > ptr;
}

size_t CMappedGraphics::GetSize() const { return mSize; }

const void* CMappedGraphics::GetAddress() const {
  return static_cast< const uchar* >(mPool.GetMemoryBegin()) + mOffset;
}

void* CMappedGraphics::Write(size_t offset, const void* data, size_t len) {
  return mPool.Write(mOffset + offset, data, len);
}

void* CMappedGraphics::Address() {
  return static_cast< uchar* >(const_cast< void* >(mPool.GetMemoryBegin())) + mOffset;
}

bool CMappedGraphics::IsType(EType type) const { return (type & 2) != 0; }

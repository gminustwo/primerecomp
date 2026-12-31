#include "Kyoto/FileSystem/CFSBuffer.hpp"

#include "rstl/algorithm.hpp"

CFSBuffer::CFSBuffer()
: mHandle(~0ul), mStart(0), mIntersectionStart(0), mIntersectionEnd(0), mEnd(0) {}

CFSBuffer::~CFSBuffer() {}

ulong CFSBuffer::GetSize() const { return GetMaxSize(); }

void CFSBuffer::Validate(const ulong& handle, ulong offset, ulong len) {
  if (len != 0 && GetSize() >= len) {
    mHandle = handle;
    mStart = offset;
    mEnd = offset + len;
  }
}

void* CFSBuffer::Invalidate() {
  mHandle = ~0ul;
  mStart = 0;
  mEnd = 0;
  mIntersectionStart = 0;
  mIntersectionEnd = 0;
  return GetMemory();
}

bool CFSBuffer::CalcIntersection(const ulong& handle, ulong offset, ulong len) {
  if (handle == mHandle && offset + len > mStart && mEnd > offset) {
    mIntersectionStart = rstl::max_val(mStart, offset);
    mIntersectionEnd = rstl::min_val(offset + len, mEnd);
    return true;
  }
  mIntersectionStart = 0;
  mIntersectionEnd = 0;
  return false;
}

bool CFSBuffer::GetIntersectionRange(ulong& start, ulong& size) const {
  if (mIntersectionStart < mIntersectionEnd) {
    start = mIntersectionStart;
    size = mIntersectionEnd - mIntersectionStart;
    return true;
  }
  return false;
}

void* CFSBuffer::GetIntersectionMemory() const {
  if (mIntersectionStart < mIntersectionEnd) {
    return static_cast< uchar* >(GetMemory()) + mIntersectionStart - mStart;
  }
  return nullptr;
}

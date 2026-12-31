#include "Kyoto/Alloc/CFrameAllocator.hpp"

CFrameAllocator::CFrameAllocator(void* ptr, size_t len)
: mStart(static_cast< uchar* >(ptr)), mEnd(mStart + len), mLower(mStart), mUpper(mEnd) {}

void* CFrameAllocator::AllocLower(size_t len) {
  const uchar* ptr = mLower;
  if (ptr + len > mUpper) {
    return nullptr;
  }
  mLower = ptr + len;
  return const_cast< uchar* >(ptr);
}

void* CFrameAllocator::RequestLower(size_t ptr, size_t len) {
  const uchar* start = reinterpret_cast< const uchar* >(ptr);
  if (start + len > mUpper) {
    return nullptr;
  }
  mLower = start + len;
  return const_cast< uchar* >(start);
}

void* CFrameAllocator::AllocUpper(size_t len) {
  const uchar* ptr = mUpper - len;
  if (mLower > ptr) {
    return nullptr;
  }
  mUpper = ptr;
  return const_cast< uchar* >(ptr);
}

void* CFrameAllocator::RequestUpper(size_t ptr, size_t) {
  const uchar* start = reinterpret_cast< const uchar* >(ptr);
  if (mLower > start) {
    return nullptr;
  }
  mUpper = start;
  return const_cast< uchar* >(start);
}

void* CFrameAllocator::AllocLower(size_t len, size_t align) {
  const size_t start = (reinterpret_cast< size_t >(mLower) + align - 1) & -align;
  const uchar* ptr = reinterpret_cast< const uchar* >(start);
  if (ptr + len > mUpper) {
    return nullptr;
  }
  mLower = ptr + len;
  return const_cast< uchar* >(ptr);
}

void* CFrameAllocator::AllocUpper(size_t len, size_t align) {
  const size_t start = (reinterpret_cast< size_t >(mUpper) - len) & -align;
  const uchar* ptr = reinterpret_cast< const uchar* >(start);
  if (mLower > ptr) {
    return nullptr;
  }
  mUpper = ptr;
  return const_cast< uchar* >(ptr);
}

void CFrameAllocator::ReleaseLower(const void* ptr) {
  mLower = ptr != nullptr ? static_cast< const uchar* >(ptr) : mStart;
}

void CFrameAllocator::ReleaseUpper(const void* ptr) {
  mUpper = ptr != nullptr ? static_cast< const uchar* >(ptr) : mEnd;
}

void CFrameAllocator::ReleaseAll() {
  mLower = mStart;
  mUpper = mEnd;
}

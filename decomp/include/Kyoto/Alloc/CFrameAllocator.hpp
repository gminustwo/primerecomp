#pragma once

#include "types.h"

// Hands out one block of memory from both ends.
class CFrameAllocator {
public:
  CFrameAllocator(void* ptr, size_t len);

  void* AllocLower(size_t len);
  void* AllocLower(size_t len, size_t align);
  void* RequestLower(size_t ptr, size_t len); // an address of the caller's choice
  void* AllocUpper(size_t len);
  void* AllocUpper(size_t len, size_t align);
  void* RequestUpper(size_t ptr, size_t len);
  void ReleaseLower(const void* ptr);
  void ReleaseUpper(const void* ptr);
  void ReleaseAll();

  // How much is left for blocks of this alignment.
  inline size_t GetAvailable(size_t align) const {
    const size_t lower = reinterpret_cast< size_t >(mLower);
    const size_t upper = reinterpret_cast< size_t >(mUpper) & ~(align - 1);
    return upper >= lower ? upper - lower : 0;
  }
  inline size_t GetAvailable() const { return size_t(mUpper - mLower); }
  inline bool HasAllocations() const { return mLower != mStart || mUpper != mEnd; }
  inline bool Contains(const void* ptr) const { return ptr >= mStart && ptr < mEnd; }
  inline bool ContainsLower(const void* ptr) const { return ptr >= mStart && ptr < mLower; }
  inline bool ContainsUpper(const void* ptr) const { return ptr >= mUpper && ptr < mEnd; }
  inline const uchar* GetStart() const { return mStart; }
  inline const uchar* GetEnd() const { return mEnd; }
  inline const uchar* GetLower() const { return mLower; }
  inline const uchar* GetUpper() const { return mUpper; }

private:
  const uchar* mStart;
  const uchar* mEnd;
  const uchar* mLower;
  const uchar* mUpper;
};
CHECK_SIZEOF(CFrameAllocator, 0x20);

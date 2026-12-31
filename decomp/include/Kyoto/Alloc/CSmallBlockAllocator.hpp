#pragma once

#include "Kyoto/Alloc/NPowerBlock.hpp"
#include "types.h"

// An NPowerBlock allocator for up to 4 GB of addresses, with the pieces of memory it got.
class CSmallBlockAllocator {
public:
  struct SBlockInfo {
    inline SBlockInfo()
    : mSheet(uint(-1)), mNumBlocks(uint(-1)), mBlock(uint(-1)), mNumAllocs(uint(-1))
    , mAlloc(uint(-1)) {}
    inline SBlockInfo(uint sheet, const NPowerBlock::SBlockInfo& info)
    : mSheet(sheet), mNumBlocks(info.mNumBlocks), mBlock(info.mBlock), mNumAllocs(info.mNumAllocs)
    , mAlloc(info.mAlloc) {}

    uint mSheet;
    uint mNumBlocks;
    uint mBlock;
    uint mNumAllocs;
    uint mAlloc;
  };
  struct SAllocInfo {
    enum EFlag { kAIF_Allocated = 1, kAIF_Internal = 2, kAIF_Untouched = 4 }; // bits

    inline SAllocInfo() : mPtr(nullptr), mSize(0), mFlags(0) {}
    inline SAllocInfo(const void* ptr, size_t size, uint flags)
    : mPtr(ptr), mSize(size), mFlags(flags) {}

    const void* mPtr;
    size_t mSize;
    uint mFlags;
  };
  typedef uint (*FEnumCallback)(const SBlockInfo& block, const SAllocInfo& alloc, void* context);

  // A piece of memory. This lies in its first sheet.
  struct SHeap {
    SHeap(void* ptr, size_t len, SHeap* next, void* unused);

    uchar* mStart;
    uchar* mEnd;
    SHeap* mNext;
    uchar* mUnused; // the first sheet the allocator doesn't have yet
  };

  CSmallBlockAllocator(const void* begin, const void* end);

  size_t GetMemorySize() const;
  size_t GetUsableSize() const;
  size_t GetLargestAvailableSize() const;
  void* Alloc(size_t len, size_t align);
  bool Free(void* ptr);
  bool Contains(const void* ptr) const;
  size_t GetSize(const void* ptr) const;
  uint Expand(void* ptr, size_t len); // returns the number of sheets
  void* Contract(size_t* len);
  bool HasExpansions() const;
  SBlockInfo GetBlockInfo(const void* ptr) const;
  SAllocInfo GetAllocInfo(const void* ptr) const;
  uint Enumerate(FEnumCallback callback, void* context) const;

  inline uint GetNumAllocs() const { return mNumAllocs; }

private:
  typedef NPowerBlock::TAllocator< 12, NPowerBlock::TRangeMap< 3, 12 > > TPowerAllocator;

  struct SEnumContext {
    FEnumCallback mCallback;
    void* mContext;
    uint mSheet;
    const SHeap* mHeap;
  };
  static uint EnumCallbackPower(const NPowerBlock::SBlockInfo& block,
                                const NPowerBlock::SAllocInfo& alloc, void* context);

  uchar* mBegin;
  uchar* mEnd;
  SHeap* mHeaps;
  TPowerAllocator mAllocator;
  uint mNumAllocs;
};
CHECK_SIZEOF(CSmallBlockAllocator::SBlockInfo, 0x14);
CHECK_SIZEOF(CSmallBlockAllocator::SAllocInfo, 0x18);
CHECK_SIZEOF(CSmallBlockAllocator, 0x58);

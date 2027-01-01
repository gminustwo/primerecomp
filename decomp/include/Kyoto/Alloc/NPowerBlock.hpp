#pragma once

#include "types.h"

// Small blocks whose sizes are powers of two. Memory comes in sheets of 1 MB, a sheet has 256 blocks of 4 KB, and a
// block is cut into pieces of one size. A sheet's first block holds the headers: the first is the sheet's own, the
// others are those of its other blocks. Places are kept as 32-bit offsets from a base, headers as their numbers.
namespace NPowerBlock {

struct SBlockInfo {
  uint mNumBlocks; // of the kind there are in what they are in
  uint mBlock;
  uint mNumAllocs;
  uint mAlloc;
};

struct SAllocInfo {
  const void* mPtr;
  size_t mSize;
  bool mAllocated;
  bool mHeader;
  bool mUntouched; // never handed out so far
};

enum : uint { kNone = uint(-1) };

// What was given back, as a list through the memory itself.
class CPool {
public:
  CPool();

  void* Alloc(const void* base);
  void Free(const void* base, void* ptr);
  void ReleaseAll();
  ushort Enumerate(const void* base, ushort (*callback)(const void*, const void*, void*),
                   void* context) const;

  inline void* AllocInline(const void* base) {
    if (mHead == kNone) {
      return nullptr;
    }
    uchar* ptr = static_cast< uchar* >(const_cast< void* >(base)) + mHead;
    mHead = *reinterpret_cast< uint* >(ptr);
    return ptr;
  }
  inline void FreeInline(const void* base, void* ptr) {
    *static_cast< uint* >(ptr) = mHead;
    mHead = static_cast< uint >(reinterpret_cast< size_t >(ptr) - reinterpret_cast< size_t >(base));
  }
  inline void ReleaseAllInline() { mHead = kNone; }
  inline uint GetHead() const { return mHead; }

private:
  uint mHead;
};
CHECK_SIZEOF(CPool, 0x4);

typedef uint (*FEnumCallback)(const SBlockInfo& block, const SAllocInfo& alloc, void* context);
struct SEnumContext {
  FEnumCallback mCallback;
  void* mContext;
};
typedef uint (*FHeaderCallback)(const void* base, const SBlockInfo& block, const SAllocInfo& alloc,
                                void* context);

// Each parameter is a power of two: of what all of them lie in, of what one of them has, of its smallest pieces.
// The first Reserved pieces are the headers.
template < uchar RangePower, uchar SizePower, uchar MinPower, ushort Reserved >
class THeader {
public:
  enum : size_t { kRangeMask = (size_t(1) << RangePower) - 1 };
  enum { kHeaderPower = 4 };

  inline void Initialize(uchar power) {
    mPrev = kNone;
    mNext = kNone;
    mPool.ReleaseAllInline();
    mCount = Reserved;
    mPower = power;
  }
  inline void Release() {
    mPool.ReleaseAllInline();
    mCount = 0;
  }

  inline ushort GetCapacity() const { return static_cast< ushort >(1 << (SizePower - mPower)); }
  inline ushort GetIndex() const {
    return static_cast< ushort >((Address() & kRangeMask) >> kHeaderPower);
  }
  inline uchar* GetMemory() const {
    return reinterpret_cast< uchar* >((Address() & ~kRangeMask) +
                                      ((Address() & kRangeMask) << (SizePower - kHeaderPower)));
  }
  inline size_t GetAllocSize() const { return size_t(1) << mPower; }
  inline size_t GetAvailable() const {
    return (size_t(1) << SizePower) - (size_t(mCount) << mPower);
  }
  inline bool IsFull() const { return mCount == GetCapacity(); }

  inline void* Alloc(const void* base) {
    if (void* ptr = mPool.AllocInline(base)) {
      ++mCount;
      return ptr;
    }
    if (mCount < GetCapacity()) {
      void* ptr = GetMemory() + static_cast< uint >(mCount << mPower);
      ++mCount;
      return ptr;
    }
    return nullptr;
  }
  inline void Free(const void* base, void* ptr) {
    mPool.FreeInline(base, ptr);
    --mCount;
  }

  uint Enumerate(const void* base, FHeaderCallback callback, void* context) const;

  uint mPrev;
  uint mNext;
  CPool mPool;
  ushort mCount; // from the beginning, without those in the pool
  uchar mPower;

private:
  // Which pieces are in the pool.
  struct SFreeBits {
    inline SFreeBits(const void* memory, uchar power) : mMemory(memory), mPower(power), mBits() {}

    inline void Set(const void* ptr) {
      const size_t i = (reinterpret_cast< size_t >(ptr) - reinterpret_cast< size_t >(mMemory)) >> mPower;
      mBits[i >> 3] |= 1 << (i & 7);
    }
    inline bool Has(uint i) const { return (mBits[i >> 3] >> (i & 7)) & 1; }

    const void* mMemory;
    uchar mPower;
    uchar mBits[0x20 * 2];
  };

  inline size_t Address() const { return reinterpret_cast< size_t >(this); }
};

template < uchar RangePower, uchar SizePower, uchar MinPower, ushort Reserved >
inline uint THeader< RangePower, SizePower, MinPower, Reserved >::Enumerate(
    const void* base, FHeaderCallback callback, void* context) const {
  const uchar* ptr = GetMemory();
  const size_t size = GetAllocSize();
  const ushort capacity = GetCapacity();
  const uint numBlocks = 1 << (RangePower - SizePower);
  const uint block = GetIndex();
  SFreeBits free(ptr, mPower);
  uint numFree = 0;
  for (uint place = mPool.GetHead(); place != kNone; ++numFree) {
    const uchar* freePtr = static_cast< const uchar* >(base) + place;
    free.Set(freePtr);
    place = *reinterpret_cast< const uint* >(freePtr);
  }
  const ushort count = static_cast< ushort >(mCount + numFree);
  uint result = 0;
  for (ushort i = 0; i < Reserved; ++i, ptr += size) {
    const SBlockInfo blockInfo = {numBlocks, block, capacity, i};
    const SAllocInfo allocInfo = {ptr, size, true, true, false};
    result += callback(base, blockInfo, allocInfo, context);
  }
  for (ushort i = Reserved; i < count; ++i, ptr += size) {
    const SBlockInfo blockInfo = {numBlocks, block, capacity, i};
    const SAllocInfo allocInfo = {ptr, size, !free.Has(i), false, false};
    result += callback(base, blockInfo, allocInfo, context);
  }
  for (ushort i = count; i < capacity; ++i, ptr += size) {
    const SBlockInfo blockInfo = {numBlocks, block, capacity, i};
    const SAllocInfo allocInfo = {ptr, size, false, false, true};
    result += callback(base, blockInfo, allocInfo, context);
  }
  return result;
}

// Headers in a list, by their numbers from the base.
template < typename Header >
class TList {
public:
  inline TList() : mHead(kNone) {}

  static inline Header* Get(const void* base, uint i) {
    return base != nullptr && i != kNone ? At(base, i) : nullptr;
  }
  inline bool IsEmpty() const { return mHead == kNone; }
  inline Header* GetFront(const void* base) const {
    return mHead != kNone ? At(base, mHead) : nullptr;
  }
  inline void PushFront(const void* base, Header* header) {
    header->mPrev = kNone;
    header->mNext = mHead;
    const uint i = static_cast< uint >(
        (reinterpret_cast< size_t >(header) - reinterpret_cast< size_t >(base)) >> 4);
    if (mHead != kNone) {
      At(base, mHead)->mPrev = i;
    }
    mHead = i;
  }
  inline Header* PopFront(const void* base) {
    if (mHead == kNone) {
      return nullptr;
    }
    Header* header = At(base, mHead);
    const uint next = header->mNext;
    if (Header* nextHeader = Get(base, next)) {
      nextHeader->mPrev = kNone;
    }
    mHead = next;
    return header;
  }
  inline void Remove(const void* base, Header* header) {
    if (Header* next = Get(base, header->mNext)) {
      next->mPrev = header->mPrev;
    }
    if (Header* prev = Get(base, header->mPrev)) {
      prev->mNext = header->mNext;
    } else {
      mHead = header->mNext;
    }
  }
  // Until the callback returns false.
  inline void Traverse(const void* base, bool (*callback)(const void*, const Header&, void*),
                       void* context) const {
    for (const Header* header = Get(base, mHead);
         header != nullptr && callback(base, *header, context);
         header = Get(base, header->mNext)) {
    }
  }

private:
  static inline Header* At(const void* base, uint i) {
    return static_cast< Header* >(const_cast< void* >(base)) + i;
  }

  uint mHead;
};

// Which list a size belongs to: one for each power of two.
template < uchar MinPower, uchar MaxPower >
struct TRangeMap {
  enum { kNumLists = MaxPower - MinPower + 1, kMinPower = MinPower };

  static inline uint GetList(size_t len) {
    return len <= (1 << MinPower) ? 0
                                  : 32 - __builtin_clz(static_cast< uint >(len) - 1) - MinPower;
  }
};

template < uchar BlockPower, typename Map >
class TAllocator {
public:
  enum { kSheetPower = 20 };
  typedef THeader< kSheetPower, kSheetPower, BlockPower, 1 > CSheet;
  typedef THeader< kSheetPower, BlockPower, Map::kMinPower, 0 > CBlock;

  TAllocator();

  static bool IsAllocSizeValid(size_t len, size_t align);
  static bool IsAllocRangeValid(const void* begin, const void* end);

  bool HasAllocations(const void* base) const;
  size_t GetUsableSize(const void* base) const;
  size_t GetLargestAvailableSize(const void* base) const;
  void* Alloc(const void* base, size_t len, size_t align);
  void Free(const void* base, void* ptr);
  size_t GetSize(const void* base, const void* ptr) const;
  bool Expand(const void* base, void* ptr, size_t len); // by one sheet
  void* Contract(const void* base);                     // by one sheet: returns it
  bool HasExpansions(const void* base) const;
  SBlockInfo GetBlockInfo(const void* base, const void* ptr) const;
  SAllocInfo GetAllocInfo(const void* base, const void* ptr) const;
  uint Enumerate(const void* base, const void* sheet, size_t len, FEnumCallback callback,
                 void* context) const;

private:
  static uint EnumCallbackSheet(const void* base, const SBlockInfo& block, const SAllocInfo& alloc,
                                void* context);
  static uint EnumCallbackBlock(const void* base, const SBlockInfo& block, const SAllocInfo& alloc,
                                void* context);
  static bool TravCallbackUsableSizeSheet(const void* base, const CSheet& sheet, void* context);
  static bool TravCallbackUsableSizeBlock(const void* base, const CBlock& block, void* context);

  static CSheet* Sheet(void* ptr);
  static const CSheet* GetSheet(const void* ptr);
  static CBlock* Block(void* ptr);
  static const CBlock* GetBlock(const void* ptr);
  static inline size_t SheetAddress(const void* ptr) {
    return reinterpret_cast< size_t >(ptr) & ~((size_t(1) << kSheetPower) - 1);
  }
  static inline size_t BlockAddress(const void* ptr) { // of its header
    const size_t block = reinterpret_cast< size_t >(ptr) & ~((size_t(1) << BlockPower) - 1);
    return SheetAddress(ptr) + ((block - SheetAddress(ptr)) >> (BlockPower - CBlock::kHeaderPower));
  }

  CBlock* AllocBlock(const void* base, uchar power);
  void FreeBlock(const void* base, CBlock* block);
  CSheet* AllocSheet(const void* base);
  void FreeSheet(const void* base, CSheet* sheet);

  TList< CBlock > mBlocks[Map::kNumLists]; // those with room
  TList< CBlock > mFullBlocks;
  TList< CSheet > mSheets; // those with room
  TList< CSheet > mFullSheets;
  TList< CSheet > mFreeSheets;
};

template < uchar BlockPower, typename Map >
TAllocator< BlockPower, Map >::TAllocator() {}

template < uchar BlockPower, typename Map >
bool TAllocator< BlockPower, Map >::IsAllocSizeValid(size_t len, size_t align) {
  return ((len + align - 1) & -align) <= size_t(1) << BlockPower;
}

template < uchar BlockPower, typename Map >
bool TAllocator< BlockPower, Map >::IsAllocRangeValid(const void* begin, const void* end) {
  return begin <= end && static_cast< const uchar* >(end) - static_cast< const uchar* >(begin) <
                             long(1) << 32;
}

template < uchar BlockPower, typename Map >
bool TAllocator< BlockPower, Map >::HasAllocations(const void*) const {
  return !mSheets.IsEmpty() || !mFullSheets.IsEmpty();
}

template < uchar BlockPower, typename Map >
inline bool TAllocator< BlockPower, Map >::TravCallbackUsableSizeSheet(const void*,
                                                                       const CSheet& sheet,
                                                                       void* context) {
  *static_cast< size_t* >(context) += sheet.GetAvailable();
  return true;
}

template < uchar BlockPower, typename Map >
inline bool TAllocator< BlockPower, Map >::TravCallbackUsableSizeBlock(const void*,
                                                                       const CBlock& block,
                                                                       void* context) {
  *static_cast< size_t* >(context) += block.GetAvailable();
  return true;
}

template < uchar BlockPower, typename Map >
size_t TAllocator< BlockPower, Map >::GetUsableSize(const void* base) const {
  size_t result = 0;
  mFreeSheets.Traverse(base, TravCallbackUsableSizeSheet, &result);
  mSheets.Traverse(base, TravCallbackUsableSizeSheet, &result);
  for (const TList< CBlock >& blocks : mBlocks) {
    blocks.Traverse(base, TravCallbackUsableSizeBlock, &result);
  }
  return result;
}

template < uchar BlockPower, typename Map >
size_t TAllocator< BlockPower, Map >::GetLargestAvailableSize(const void*) const {
  if (!mFreeSheets.IsEmpty() || !mSheets.IsEmpty()) {
    return size_t(1) << BlockPower;
  }
  for (int i = Map::kNumLists - 1; i >= 0; --i) {
    if (!mBlocks[i].IsEmpty()) {
      return size_t(1) << (i + Map::kMinPower);
    }
  }
  return 0;
}

template < uchar BlockPower, typename Map >
void* TAllocator< BlockPower, Map >::Alloc(const void* base, size_t len, size_t align) {
  const size_t size = (len + align - 1) & -align;
  if (size > size_t(1) << BlockPower) {
    return nullptr;
  }
  const uint list = Map::GetList(size);
  if (CBlock* block = mBlocks[list].GetFront(base)) {
    void* ptr = block->Alloc(base);
    if (block->IsFull()) {
      mBlocks[list].PopFront(base);
      mFullBlocks.PushFront(base, block);
    }
    return ptr;
  }
  CBlock* block = AllocBlock(base, static_cast< uchar >(list + Map::kMinPower));
  if (block == nullptr) {
    return nullptr;
  }
  void* ptr = block->Alloc(base);
  if (block->IsFull()) {
    mFullBlocks.PushFront(base, block);
  } else {
    mBlocks[list].PushFront(base, block);
  }
  return ptr;
}

template < uchar BlockPower, typename Map >
typename TAllocator< BlockPower, Map >::CBlock*
TAllocator< BlockPower, Map >::AllocBlock(const void* base, uchar power) {
  void* memory;
  if (CSheet* sheet = mSheets.GetFront(base)) {
    memory = sheet->Alloc(base);
    if (sheet->IsFull()) {
      mSheets.PopFront(base);
      mFullSheets.PushFront(base, sheet);
    }
  } else {
    sheet = AllocSheet(base);
    if (sheet == nullptr) {
      return nullptr;
    }
    memory = sheet->Alloc(base);
    if (sheet->IsFull()) {
      mFullSheets.PushFront(base, sheet);
    } else {
      mSheets.PushFront(base, sheet);
    }
  }
  CBlock* block = Block(memory);
  block->Initialize(power);
  return block;
}

template < uchar BlockPower, typename Map >
void TAllocator< BlockPower, Map >::Free(const void* base, void* ptr) {
  CBlock* block = Block(ptr);
  const uint list = block->mPower - Map::kMinPower;
  if (block->IsFull()) {
    mFullBlocks.Remove(base, block);
    mBlocks[list].PushFront(base, block);
  }
  block->Free(base, ptr);
  if (block->mCount == 0) {
    mBlocks[list].Remove(base, block);
    FreeBlock(base, block);
  }
}

template < uchar BlockPower, typename Map >
inline typename TAllocator< BlockPower, Map >::CBlock*
TAllocator< BlockPower, Map >::Block(void* ptr) {
  return reinterpret_cast< CBlock* >(BlockAddress(ptr));
}

template < uchar BlockPower, typename Map >
void TAllocator< BlockPower, Map >::FreeBlock(const void* base, CBlock* block) {
  void* memory = block->GetMemory();
  block->Release();
  CSheet* sheet = Sheet(memory);
  if (sheet->IsFull()) {
    mFullSheets.Remove(base, sheet);
    mSheets.PushFront(base, sheet);
  }
  sheet->Free(base, memory);
  if (sheet->mCount == 1) {
    mSheets.Remove(base, sheet);
    FreeSheet(base, sheet);
  }
}

template < uchar BlockPower, typename Map >
size_t TAllocator< BlockPower, Map >::GetSize(const void*, const void* ptr) const {
  return GetBlock(ptr)->GetAllocSize();
}

template < uchar BlockPower, typename Map >
inline const typename TAllocator< BlockPower, Map >::CBlock*
TAllocator< BlockPower, Map >::GetBlock(const void* ptr) {
  return reinterpret_cast< const CBlock* >(BlockAddress(ptr));
}

template < uchar BlockPower, typename Map >
bool TAllocator< BlockPower, Map >::Expand(const void* base, void* ptr, size_t) {
  CSheet* sheet = Sheet(ptr);
  sheet->Initialize(BlockPower);
  FreeSheet(base, sheet);
  return true;
}

template < uchar BlockPower, typename Map >
void* TAllocator< BlockPower, Map >::Contract(const void* base) {
  CSheet* sheet = AllocSheet(base);
  if (sheet == nullptr) {
    return nullptr;
  }
  sheet->Release();
  return sheet->GetMemory();
}

template < uchar BlockPower, typename Map >
bool TAllocator< BlockPower, Map >::HasExpansions(const void*) const {
  return !mFreeSheets.IsEmpty() || !mSheets.IsEmpty() || !mFullSheets.IsEmpty();
}

template < uchar BlockPower, typename Map >
SBlockInfo TAllocator< BlockPower, Map >::GetBlockInfo(const void*, const void* ptr) const {
  const CBlock* block = GetBlock(ptr);
  SBlockInfo result;
  result.mNumBlocks = 1 << (kSheetPower - BlockPower);
  result.mBlock = block->GetIndex();
  result.mNumAllocs = block->GetCapacity();
  result.mAlloc = static_cast< uint >(
      (static_cast< const uchar* >(ptr) - block->GetMemory()) >> block->mPower);
  return result;
}

template < uchar BlockPower, typename Map >
SAllocInfo TAllocator< BlockPower, Map >::GetAllocInfo(const void*, const void* ptr) const {
  SAllocInfo result;
  result.mPtr = ptr;
  result.mSize = GetBlock(ptr)->GetAllocSize();
  result.mAllocated = true;
  result.mHeader = false;
  result.mUntouched = false;
  return result;
}

template < uchar BlockPower, typename Map >
uint TAllocator< BlockPower, Map >::Enumerate(const void* base, const void* sheet, size_t,
                                              FEnumCallback callback, void* context) const {
  SEnumContext enumContext = {callback, context};
  return GetSheet(sheet)->Enumerate(base, EnumCallbackSheet, &enumContext);
}

template < uchar BlockPower, typename Map >
inline const typename TAllocator< BlockPower, Map >::CSheet*
TAllocator< BlockPower, Map >::GetSheet(const void* ptr) {
  return reinterpret_cast< const CSheet* >(SheetAddress(ptr));
}

// A sheet's blocks: goes into those that are in use or were.
template < uchar BlockPower, typename Map >
uint TAllocator< BlockPower, Map >::EnumCallbackSheet(const void* base, const SBlockInfo& block,
                                                      const SAllocInfo& alloc, void* context) {
  if (alloc.mHeader || alloc.mUntouched) {
    const SEnumContext* self = static_cast< const SEnumContext* >(context);
    return self->mCallback(block, alloc, self->mContext);
  }
  return GetBlock(alloc.mPtr)->Enumerate(base, EnumCallbackBlock, context);
}

template < uchar BlockPower, typename Map >
inline uint TAllocator< BlockPower, Map >::EnumCallbackBlock(const void*, const SBlockInfo& block,
                                                             const SAllocInfo& alloc,
                                                             void* context) {
  const SEnumContext* self = static_cast< const SEnumContext* >(context);
  return self->mCallback(block, alloc, self->mContext);
}

template < uchar BlockPower, typename Map >
inline typename TAllocator< BlockPower, Map >::CSheet*
TAllocator< BlockPower, Map >::AllocSheet(const void* base) {
  return mFreeSheets.PopFront(base);
}

template < uchar BlockPower, typename Map >
inline typename TAllocator< BlockPower, Map >::CSheet*
TAllocator< BlockPower, Map >::Sheet(void* ptr) {
  return reinterpret_cast< CSheet* >(SheetAddress(ptr));
}

template < uchar BlockPower, typename Map >
inline void TAllocator< BlockPower, Map >::FreeSheet(const void* base, CSheet* sheet) {
  mFreeSheets.PushFront(base, sheet);
}

} // namespace NPowerBlock

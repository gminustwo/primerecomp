#include "Kyoto/Streams/COutputStream.hpp"

#include "Kyoto/Alloc/CMemory.hpp"

extern "C" void* memcpy(void* dest, const void* src, size_t len);

static inline uchar* AlignUp(uchar* ptr, size_t alignment) {
  return reinterpret_cast< uchar* >((reinterpret_cast< size_t >(ptr) + (alignment - 1)) & -alignment);
}

// What is left of a buffer once its start is aligned.
static inline size_t RoomAfterAlignment(size_t len, const uchar* start, const uchar* aligned) {
  const long lost = aligned - start;
  return lost > 0 ? len - int(lost) : len;
}

COutputStream::COutputStream(size_t len, size_t alignment, IAllocator::EHint hint)
: mUnwrittenLen(0)
, mBufLen(len)
, mBufPtr(AlignUp(mScratch, alignment))
, mNumWrites(0)
, mEndian(CInputStream::kFEM_Little)
, mAdvanceOnFlush(false) {
  const size_t scratchRoom = RoomAfterAlignment(kScratchSize, mScratch, mBufPtr);
  if (scratchRoom < len) {
    mOwnedBuf.reset(static_cast< uchar* >(CMemory::Alloc(
        len, IAllocator::EHint(hint | 2), IAllocator::EScope(1), alignment, "NA", "uint8")));
    mBufPtr = AlignUp(mOwnedBuf.get(), alignment);
    mBufLen = RoomAfterAlignment(len, mOwnedBuf.get(), mBufPtr);
  } else {
    mBufLen = scratchRoom;
  }
}

COutputStream::COutputStream(uchar* ptr, size_t len)
: mUnwrittenLen(0)
, mBufLen(len)
, mBufPtr(ptr)
, mNumWrites(0)
, mEndian(CInputStream::kFEM_Little)
, mAdvanceOnFlush(true) {}

COutputStream::~COutputStream() {}

void COutputStream::PutNonNullString(const void* string) {
  const char* chars = static_cast< const char* >(string);
  size_t len = 0;
  while (chars[len] != '\0') {
    ++len;
  }
  Put(string, len);
}

void COutputStream::Put(const void* ptr, size_t len) {
  if (len == 0) {
    return;
  }
  mNumWrites += len;
  if (mUnwrittenLen + len <= mBufLen) {
    memcpy(mBufPtr + mUnwrittenLen, ptr, len);
    mUnwrittenLen += len;
    return;
  }

  const uchar* end = static_cast< const uchar* >(ptr) + len;
  while (len != 0) {
    const size_t room = mBufLen - mUnwrittenLen;
    const size_t count = len < room ? len : room;
    if (count != 0) {
      memcpy(mBufPtr + mUnwrittenLen, end - len, count);
      len -= count;
      mUnwrittenLen += count;
    } else {
      Flush();
    }
  }
}

void COutputStream::Flush() {
  if (mUnwrittenLen == 0) {
    return;
  }
  Write(mBufPtr, mUnwrittenLen);
  if (mAdvanceOnFlush) {
    mBufPtr += mUnwrittenLen;
    mBufLen = mBufLen < mUnwrittenLen ? 0 : mBufLen - mUnwrittenLen;
  }
  mUnwrittenLen = 0;
}

void COutputStream::PadToAlignment(uint alignment) {
  while (mNumWrites % alignment != 0) {
    WriteUint8(0);
  }
}

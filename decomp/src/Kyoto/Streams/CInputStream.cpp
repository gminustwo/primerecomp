#include "Kyoto/Streams/CInputStream.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Basics/CBasics.hpp"

static const size_t kPooledBufferSize = 0x1000;
static const size_t kDirectReadSize = 256; // longer reads skip the buffer

CInputStream::CInputStream(EUseDefaultPooledBuffer)
: mBlockOffset(0)
, mBlockLen(0)
, mLen(kPooledBufferSize)
, mPtr(static_cast< uchar* >(CMemoryPooled::AllocPooled(kPooledBufferSize, false,
                                                        IAllocator::ECategory(0x23), nullptr)))
, mOwned(true)
, mInMemory(false)
, mPooled(true)
, mReadPosition(0)
, mEndian(kFEM_Little) {}

CInputStream::CInputStream(size_t len, IAllocator::EHint hint)
: mBlockOffset(0)
, mBlockLen(0)
, mLen(len)
, mPtr(new ("NA", nullptr, hint) uchar[len])
, mOwned(true)
, mInMemory(false)
, mPooled(false)
, mReadPosition(0)
, mEndian(kFEM_Little) {}

CInputStream::CInputStream(void* ptr, size_t len, bool owned)
: mBlockOffset(0)
, mBlockLen(len)
, mLen(len)
, mPtr(static_cast< uchar* >(ptr))
, mOwned(owned)
, mInMemory(false)
, mPooled(false)
, mReadPosition(0)
, mEndian(kFEM_Little) {}

CInputStream::CInputStream(const void* ptr, size_t len)
: mBlockOffset(0)
, mBlockLen(len)
, mLen(len)
, mPtr(static_cast< uchar* >(const_cast< void* >(ptr)))
, mOwned(false)
, mInMemory(false)
, mPooled(false)
, mReadPosition(0)
, mEndian(kFEM_Little) {}

CInputStream::CInputStream(const SBufferAndSize& buffer, bool owned)
: mBlockOffset(0)
, mBlockLen(buffer.mSize)
, mLen(buffer.mSize)
, mPtr(static_cast< uchar* >(buffer.mBuffer))
, mOwned(owned)
, mInMemory(false)
, mPooled(false)
, mReadPosition(0)
, mEndian(kFEM_Little) {}

CInputStream::~CInputStream() {
  if (mOwned) {
    if (mPooled) {
      CMemoryPooled::FreePooled(mPtr);
    } else {
      delete[] mPtr;
    }
  }
}

bool CInputStream::InternalReadNext() {
  mBlockLen = Read(mPtr, mLen);
  mBlockOffset = 0;
  return mBlockLen != 0;
}

void CInputStream::GrabAnotherBlock() { InternalReadNext(); }

void CInputStream::ThrowException(EException, const char*) {}

CInputStream::EFileEndianMode CInputStream::GetOtherEndian(EFileEndianMode mode) {
  return mode == kFEM_Little ? kFEM_Big : kFEM_Little;
}

void CInputStream::ValidateEndian() {}

void CInputStream::Get(void* dest, size_t len, EReadAdvance advance) {
  if (len == 0) {
    return;
  }

  if (mInMemory) {
    if (mBlockLen - mBlockOffset >= len) {
      CBasics::FastMemCopy(dest, mPtr + mBlockOffset, len);
      if (advance == kRA_Advance) {
        mBlockOffset += len;
        mReadPosition += len;
      }
    }
    return;
  }

  size_t readCount = 0;
  while (len != 0) {
    const size_t blockLen = mBlockLen - mBlockOffset;
    const size_t count = len < blockLen ? len : blockLen;
    uchar* out = static_cast< uchar* >(dest) + readCount;
    if (count != 0) {
      CBasics::FastMemCopy(out, mPtr + mBlockOffset, count);
      if (advance == kRA_Advance) {
        mBlockOffset += count;
      }
      len -= count;
      readCount += count;
    } else if (len > kDirectReadSize) {
      const size_t readLen = advance == kRA_Advance ? Read(out, len) : Peek(out, len);
      len -= readLen;
      readCount += readLen;
    } else if (advance == kRA_Peek) {
      len -= Peek(out, len);
    } else {
      InternalReadNext();
    }
  }

  if (advance == kRA_Advance) {
    mReadPosition += readCount;
  }
}

bool CInputStream::SkipAhead(size_t len) {
  size_t offset = mBlockOffset;
  size_t remain = len;
  while (remain != 0) {
    const size_t blockLen = mBlockLen - offset;
    const size_t count = remain < blockLen ? remain : blockLen;
    if (count == 0) {
      if (!SkipBytes(remain)) {
        return false;
      }
      break;
    }
    offset += count;
    remain -= count;
  }

  mBlockOffset = offset;
  mReadPosition += len;
  return true;
}

// Without a destination the bytes are only passed over.
size_t CInputStream::ReadBytes(void* dest, size_t len) {
  if (len == 0) {
    return 0;
  }
  if (mBlockOffset == mBlockLen && !InternalReadNext()) {
    return 0;
  }

  size_t remain = len;
  size_t readCount = 0;
  while (readCount < len) {
    const size_t blockLen = mBlockLen - mBlockOffset;
    if (blockLen == 0) {
      // The read position isn't updated here.
      if (!InternalReadNext()) {
        return readCount;
      }
      continue;
    }

    const size_t count = remain < blockLen ? remain : blockLen;
    if (dest != nullptr) {
      CBasics::FastMemCopy(static_cast< uchar* >(dest) + readCount, mPtr + mBlockOffset, count);
    }
    mBlockOffset += count;
    readCount += count;
    remain -= count;
  }

  mReadPosition += readCount;
  return readCount;
}

const char* CInputStream::GetExceptionString() { return "(no exceptions)"; }

void CInputStream::ReadToAlignment(uint alignment) {
  while (mReadPosition % alignment != 0) {
    ReadUint8();
  }
}

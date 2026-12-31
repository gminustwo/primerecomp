#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "types.h"

class CInputStream;

// Names a type for cinput_stream_helper, which is how the game reads any type from a stream.
template < typename T >
struct TType {};

class CInputStream {
public:
  enum EUseDefaultPooledBuffer { kUDPB_Yes };
  enum EReadAdvance { kRA_Advance, kRA_Peek };
  // The order the file's numbers are in. The GameCube game only has big-endian files.
  enum EFileEndianMode { kFEM_Big, kFEM_Little };
  enum EException { kException_StreamError = 1 };
  struct SBufferAndSize {
    void* mBuffer;
    size_t mSize;
  };

  CInputStream(EUseDefaultPooledBuffer);
  CInputStream(size_t len, IAllocator::EHint hint);
  CInputStream(void* ptr, size_t len, bool owned);
  CInputStream(const void* ptr, size_t len);
  CInputStream(const SBufferAndSize& buffer, bool owned);
  virtual ~CInputStream();
  virtual size_t Read(void* dest, size_t len) = 0;
  virtual size_t Peek(void* dest, size_t len) = 0;
  virtual bool SkipBytes(size_t len) = 0;

  bool InternalReadNext();
  void GrabAnotherBlock();
  void Get(void* dest, size_t len, EReadAdvance advance);
  bool SkipAhead(size_t len);
  size_t ReadBytes(void* dest, size_t len);
  void ReadToAlignment(uint alignment);

  static void ThrowException(EException exception, const char* message);
  static const char* GetExceptionString();
  static EFileEndianMode GetOtherEndian(EFileEndianMode mode);
  void ValidateEndian();

  inline uchar ReadUint8(EReadAdvance advance = kRA_Advance) {
    uchar value = 0;
    ReadRaw(value, advance);
    return value;
  }
  inline ushort ReadUint16(EReadAdvance advance = kRA_Advance) {
    ushort value = 0;
    ReadRaw(value, advance);
    if (mEndian == kFEM_Big) {
      value = __builtin_bswap16(value);
    }
    ValidateEndian();
    return value;
  }
  inline uint ReadUint32(EReadAdvance advance = kRA_Advance) {
    uint value = 0;
    ReadRaw(value, advance);
    if (mEndian == kFEM_Big) {
      value = __builtin_bswap32(value);
    }
    ValidateEndian();
    return value;
  }
  inline ulong ReadUint64(EReadAdvance advance = kRA_Advance) {
    ulong value = 0;
    ReadRaw(value, advance);
    if (mEndian == kFEM_Big) {
      value = __builtin_bswap64(value);
    }
    ValidateEndian();
    return value;
  }
  inline char ReadInt8() { return char(ReadUint8()); }
  inline bool ReadBool() { return ReadUint8() != 0; }
  inline short ReadInt16() { return short(ReadUint16()); }
  inline int ReadInt32() { return int(ReadUint32()); }
  inline float ReadReal32() { return __builtin_bit_cast(float, ReadUint32()); }

  template < typename T >
  inline T Get(const TType< T >& type = TType< T >()) {
    return cinput_stream_helper(type, *this);
  }

  inline size_t GetReadPosition() const { return mReadPosition; }
  inline EFileEndianMode GetEndian() const { return mEndian; }
  inline void SetEndian(EFileEndianMode mode) { mEndian = mode; }

protected:
  template < typename T >
  inline void ReadRaw(T& value, EReadAdvance advance) {
    if (mInMemory) {
      value = *reinterpret_cast< const T* >(mPtr + mBlockOffset);
      if (advance == kRA_Advance) {
        mBlockOffset += sizeof(T);
        mReadPosition += sizeof(T);
      }
    } else {
      Get(&value, sizeof(T), advance);
    }
  }

  size_t mBlockOffset;
  size_t mBlockLen;
  size_t mLen;
  uchar* mPtr;
  bool mOwned;
  bool mInMemory; // the buffer holds all there is: reads needn't ask for more
  bool mPooled;   // the buffer goes back to the pool allocator
  size_t mReadPosition;
  EFileEndianMode mEndian;

  friend struct SInputStreamLayout;
};

struct SInputStreamLayout {
  CHECK_OFFSETOF(CInputStream, mBlockOffset, 0x8);
  CHECK_OFFSETOF(CInputStream, mPtr, 0x20);
  CHECK_OFFSETOF(CInputStream, mInMemory, 0x29);
  CHECK_OFFSETOF(CInputStream, mReadPosition, 0x30);
  CHECK_OFFSETOF(CInputStream, mEndian, 0x38);
};
CHECK_SIZEOF(CInputStream, 0x40);

// Anything without a helper of its own is built from the stream.
template < typename T >
inline T cinput_stream_helper(const TType< T >&, CInputStream& in) {
  return T(in);
}
inline bool cinput_stream_helper(const TType< bool >&, CInputStream& in) { return in.ReadBool(); }
inline char cinput_stream_helper(const TType< char >&, CInputStream& in) { return in.ReadInt8(); }
inline uchar cinput_stream_helper(const TType< uchar >&, CInputStream& in) { return in.ReadUint8(); }
inline short cinput_stream_helper(const TType< short >&, CInputStream& in) { return in.ReadInt16(); }
inline ushort cinput_stream_helper(const TType< ushort >&, CInputStream& in) { return in.ReadUint16(); }
inline int cinput_stream_helper(const TType< int >&, CInputStream& in) { return in.ReadInt32(); }
inline uint cinput_stream_helper(const TType< uint >&, CInputStream& in) { return in.ReadUint32(); }
inline ulong cinput_stream_helper(const TType< ulong >&, CInputStream& in) { return in.ReadUint64(); }
inline float cinput_stream_helper(const TType< float >&, CInputStream& in) { return in.ReadReal32(); }

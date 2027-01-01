#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/type_traits.hpp"
#include "types.h"

class COutputStream {
public:
  COutputStream(size_t len, size_t alignment, IAllocator::EHint hint);
  COutputStream(uchar* ptr, size_t len);
  virtual ~COutputStream();
  virtual void Write(const void* ptr, size_t len) = 0;

  void PutNonNullString(const void* string);
  void Put(const void* ptr, size_t len);
  void Flush();
  void PadToAlignment(uint alignment);

  inline void WriteUint8(uchar value) {
    if (mUnwrittenLen >= mBufLen) {
      Flush();
    }
    ++mNumWrites;
    mBufPtr[mUnwrittenLen++] = value;
  }
  inline void WriteUint16(ushort value) {
    const ushort out = mEndian == CInputStream::kFEM_Big ? __builtin_bswap16(value) : value;
    Put(&out, sizeof(out));
  }
  inline void WriteUint32(uint value) {
    const uint out = mEndian == CInputStream::kFEM_Big ? __builtin_bswap32(value) : value;
    Put(&out, sizeof(out));
  }
  inline void WriteUint64(ulong value) {
    const ulong out = mEndian == CInputStream::kFEM_Big ? __builtin_bswap64(value) : value;
    Put(&out, sizeof(out));
  }
  inline void WriteBool(bool value) { WriteUint8(value ? 1 : 0); }
  inline void WriteInt32(int value) { WriteUint32(uint(value)); }
  inline void WriteReal32(float value) { WriteUint32(__builtin_bit_cast(uint, value)); }

  inline size_t GetWrittenBytes() const { return mNumWrites; }

private:
  static const size_t kScratchSize = 0x60;

  size_t mUnwrittenLen;
  size_t mBufLen;
  rstl::single_ptr< uchar > mOwnedBuf;
  uchar* mBufPtr; // the aligned part of mOwnedBuf or mScratch
  size_t mNumWrites;
  CInputStream::EFileEndianMode mEndian;
  bool mAdvanceOnFlush; // a memory stream: Write does nothing and the buffer moves on
  uchar mScratch[kScratchSize];

  friend struct SOutputStreamLayout;
};

struct SOutputStreamLayout {
  CHECK_OFFSETOF(COutputStream, mOwnedBuf, 0x18);
  CHECK_OFFSETOF(COutputStream, mNumWrites, 0x28);
  CHECK_OFFSETOF(COutputStream, mEndian, 0x30);
  CHECK_OFFSETOF(COutputStream, mScratch, 0x35);
};
CHECK_SIZEOF(COutputStream, 0x98);

// Anything without a helper of its own writes itself.
template < typename T >
inline typename std::enable_if< rstl::is_class< T >::value, void >::type coutput_stream_helper(const T& value,
                                                                                               COutputStream& out) {
  value.PutTo(out);
}
inline void coutput_stream_helper(const bool& value, COutputStream& out) { out.WriteBool(value); }
inline void coutput_stream_helper(const uchar& value, COutputStream& out) { out.WriteUint8(value); }
inline void coutput_stream_helper(const ushort& value, COutputStream& out) { out.WriteUint16(value); }
inline void coutput_stream_helper(const int& value, COutputStream& out) { out.WriteInt32(value); }
inline void coutput_stream_helper(const uint& value, COutputStream& out) { out.WriteUint32(value); }
inline void coutput_stream_helper(const ulong& value, COutputStream& out) { out.WriteUint64(value); }
inline void coutput_stream_helper(const float& value, COutputStream& out) { out.WriteReal32(value); }

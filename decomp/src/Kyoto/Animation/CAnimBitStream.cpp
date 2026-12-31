#include "Kyoto/Animation/CAnimBitStream.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Streams/CDataStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/algorithm.hpp"

inline void CAnimBitStream::MoveTo(ulong bit) {
  mPosition = uint(bit >> 6) * uint(sizeof(ulong));
  const uint rest = uint(bit) & 63;
  if (rest != 0) {
    const ulong bits = Block(mPosition);
    mBitCount = int(64 - rest);
    mPosition += sizeof(ulong);
    mBits = bits >> rest;
  } else {
    mBitCount = 0;
    mBits = 0;
  }
}

CAnimBitStream::CAnimBitStream(EMode mode)
: mData(nullptr), mBits(0), mBitCount(0), mPosition(0), mMode(mode), mSize(0) {}

CAnimBitStream::CAnimBitStream(const uchar* data, EMode mode, uint size)
: mData(const_cast< uchar* >(data)), mBits(0), mBitCount(0), mPosition(0), mMode(mode), mSize(size) {}

CAnimBitStream::CAnimBitStream(const uchar* data, EMode mode, uint size, uint bit)
: mData(const_cast< uchar* >(data)), mBits(0), mBitCount(0), mPosition(0), mMode(mode), mSize(size) {
  if (mData != nullptr && bit != 0) {
    MoveTo(bit);
  }
}

void CAnimBitStream::Seek(ulong bit) {
  if (GetBitPosition() != bit && mData != nullptr) {
    MoveTo(bit);
  }
}

CAnimBitStream::CAnimBitStream(CDataStream& in)
: mData(const_cast< uchar* >(in.GetData()) + in.GetPosition())
, mBits(0)
, mBitCount(0)
, mPosition(0)
, mMode(kM_Read)
, mSize(uint(in.GetCapacity()) - uint(in.GetPosition())) {}

CAnimBitStream& CAnimBitStream::operator=(const CAnimBitStream& other) {
  mData = other.mData;
  mBits = other.mBits;
  mBitCount = other.mBitCount;
  mPosition = other.mPosition;
  mBuffer = other.mBuffer;
  mMode = other.mMode;
  mSize = other.mSize;
  if (other.mData == other.mBuffer.data()) {
    mData = mBuffer.data();
  }
  if (mData == nullptr && mBitCount != 0) {
    IncreaseCapacity(sizeof(ulong));
    *reinterpret_cast< ulong* >(mBuffer.data() + mPosition) = mBits;
  }
  return *this;
}

void CAnimBitStream::IncreaseCapacity(uint size) {
  const int more = int(size) - mBuffer.size();
  if (more > 0) {
    const int grow = rstl::max_val(rstl::max_val(more, int(sizeof(ulong))), mBuffer.size() >> 2);
    const uint total = (uint(grow + 7) & ~7u) + uint(mBuffer.size());
    mBuffer.resize_uninitialized(ulong(total));
    mSize = total;
    mData = mBuffer.data();
  }
}

CAnimBitStream::~CAnimBitStream() {}

void CAnimBitStream::Flush() {
  if (mSize < mPosition + sizeof(ulong)) {
    IncreaseCapacity(mPosition + sizeof(ulong));
  }
  Block(mPosition) = mBits;
}

void CAnimBitStream::Pad() {
  if (mBitCount != 0) {
    WriteBlock(mBits);
    mBitCount = 0;
    mBits = 0;
  }
}

void CAnimBitStream::WriteBlock(ulong bits) {
  if (mSize < mPosition + uint(sizeof(ulong))) {
    IncreaseCapacity(mPosition + sizeof(ulong));
  }
  Block(mPosition) = bits;
  mPosition += sizeof(ulong);
}

void CAnimBitStream::WriteOverflow() const {}

void CAnimBitStream::ReadOverflow() const {}

void CAnimBitStream::Init(const uchar* data, long bit, uint size) {
  mData = const_cast< uchar* >(data);
  mSize = size;
  Reset();
  if (mData != nullptr && bit != 0) {
    MoveTo(ulong(bit));
  }
}

void CAnimBitStream::Reset() {
  mBits = 0;
  mBitCount = 0;
  mPosition = 0;
}

void CAnimBitStream::Load(CDataStream& in) {
  Reset();
  const uint size = uint(ulong(in.ReadInt64() + 63) >> 3) & ~7u;
  mBuffer.resize_uninitialized(ulong(size));
  in.Read(mBuffer.data(), int(size));
  mData = mBuffer.data();
  mSize = uint(mBuffer.size());
}

void CAnimBitStream::PutTo(COutputStream& out) const {
  out.WriteUint64(uint(mBitCount) + mPosition * 8);
  out.Put(mData, mPosition);
  if (mBitCount != 0) {
    out.WriteUint64(mBits);
  }
}

void CAnimBitStream::WritePatch(ulong value, int count, long bit) {
  const ulong end = mPosition + uint(sizeof(ulong));
  ulong at = end - ((end - ulong(bit >> 3) + 7) & ~7ul);
  const int first = (int(bit) - int(at) * 8) & 63;
  ulong& bits = at == mPosition ? mBits : Block(at);
  bits = (bits & ~(~(~0ul << count) << first)) | value << first;
  if (first + count > 64) {
    at += sizeof(ulong);
    ulong& next = at == mPosition ? mBits : Block(at);
    next = (next & (~0ul << (count - (64 - first)))) | value >> (64 - first);
  }
}

void CAnimBitStream::WriteBytes(const uchar* data, uint size) {
  if (mSize < mPosition + size) {
    IncreaseCapacity(mPosition + size);
  }
  CBasics::FastMemCopy(mData + mPosition, data, size);
  mPosition += (size + 7) & ~7u;
}

void CAnimBitStream::WriteBitStream(const CAnimBitStream& other) {
  for (uint at = 0; at < other.mPosition; at += sizeof(ulong)) {
    WriteBits(*reinterpret_cast< const ulong* >(other.mData + at), 64);
  }
  if (other.mBitCount != 0) {
    WriteBits(other.mBits, other.mBitCount);
  }
}

float CAnimBitStream::ReadReal32() { return __builtin_bit_cast(float, uint(ReadBits(32))); }

void CAnimBitStream::WriteReal32(float value) { WriteBits(__builtin_bit_cast(uint, value), 32); }

void CAnimBitStream::ReadQuaternion(CQuaternion& out) {
  float* const to = reinterpret_cast< float* >(&out);
  to[0] = ReadReal32();
  to[1] = ReadReal32();
  to[2] = ReadReal32();
  to[3] = ReadReal32();
}

void CAnimBitStream::WriteQuaternion(const CQuaternion& value) {
  const float* const from = reinterpret_cast< const float* >(&value);
  WriteReal32(from[0]);
  WriteReal32(from[1]);
  WriteReal32(from[2]);
  WriteReal32(from[3]);
}

void CAnimBitStream::ReadVector3f(CVector3f& out) {
  float* const to = reinterpret_cast< float* >(&out);
  to[0] = ReadReal32();
  to[1] = ReadReal32();
  to[2] = ReadReal32();
}

void CAnimBitStream::WriteVector3f(const CVector3f& value) {
  const float* const from = reinterpret_cast< const float* >(&value);
  WriteReal32(from[0]);
  WriteReal32(from[1]);
  WriteReal32(from[2]);
}

void CAnimBitStream::ReadGuid(CGuid& out) {
  uchar* const to = reinterpret_cast< uchar* >(&out);
  for (uint i = 0; i < sizeof(CGuid); ++i) {
    to[i] = uchar(ReadBits(8));
  }
}

void CAnimBitStream::WriteGuid(const CGuid& value) {
  const uchar* const from = reinterpret_cast< const uchar* >(&value);
  for (uint i = 0; i < sizeof(CGuid); ++i) {
    WriteBits(from[i], 8);
  }
}

void CAnimBitStream::WriteString(const rstl::string& value) {
  WriteByteData(reinterpret_cast< const uchar* >(value.data()), int(value.length()));
}

void CAnimBitStream::WriteByteData(const uchar* data, int size) {
  WriteBits(ulong(long(size)), 32);
  for (int i = 0; i < size; ++i) {
    WriteBits(data[i], 8);
  }
}

void CAnimBitStream::WriteNotEnoughBits() const {}

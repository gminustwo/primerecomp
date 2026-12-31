#pragma once

#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CDataStream;
class CGuid;
class COutputStream;
class CQuaternion;
class CVector3f;

// Numbers of any size in bits, lowest bit first, 64 bits in memory at a time. The names of the fields are guesses.
class CAnimBitStream {
public:
  enum EMode {
    kM_Read,
    kM_Write,
  };

  CAnimBitStream(EMode mode);
  CAnimBitStream(const uchar* data, EMode mode, uint size);
  CAnimBitStream(const uchar* data, EMode mode, uint size, uint bit);
  CAnimBitStream(CDataStream& in);
  ~CAnimBitStream();
  CAnimBitStream& operator=(const CAnimBitStream& other);

  void Init(const uchar* data, long bit, uint size);
  void Reset();
  void Seek(ulong bit);
  void Load(CDataStream& in);
  void PutTo(COutputStream& out) const;

  float ReadReal32();
  void ReadQuaternion(CQuaternion& out);
  void ReadVector3f(CVector3f& out);
  void ReadGuid(CGuid& out);

  void IncreaseCapacity(uint size);
  void Flush();
  void Pad();
  void WriteBlock(ulong bits);
  void WritePatch(ulong value, int count, long bit);
  void WriteBytes(const uchar* data, uint size);
  void WriteBitStream(const CAnimBitStream& other);
  void WriteReal32(float value);
  void WriteQuaternion(const CQuaternion& value);
  void WriteVector3f(const CVector3f& value);
  void WriteGuid(const CGuid& value);
  void WriteString(const rstl::string& value);
  void WriteByteData(const uchar* data, int size);

  // They did something in builds for development only.
  void WriteOverflow() const;
  void ReadOverflow() const;
  void WriteNotEnoughBits() const;

  // The game inlines these; the names are guesses.
  inline uint GetBitPosition() const { return mPosition * 8 - uint(mBitCount); }
  inline ulong ReadBits(int count) {
    ulong bits = mBits;
    int used = count;
    if (mBitCount < count) {
      if (mPosition + sizeof(ulong) > mSize) {
        ReadOverflow();
      }
      const ulong next = *reinterpret_cast< const ulong* >(mData + mPosition);
      bits |= next << mBitCount;
      used = count - mBitCount;
      mBits = next;
      mBitCount += 64;
      mPosition += sizeof(ulong);
    }
    mBits >>= used;
    mBitCount -= count;
    return bits & ~(~0ul << count);
  }
  inline bool ReadBit() { return ReadBits(1) != 0; }

private:
  inline void WriteBits(ulong value, int count) {
    mBits |= value << mBitCount;
    mBitCount += count;
    if (mBitCount >= 64) {
      WriteBlock(mBits);
      mBitCount -= 64;
      const int used = count - mBitCount;
      mBits = used != 64 ? value >> used : 0;
    }
  }
  inline void MoveTo(ulong bit);
  inline ulong& Block(ulong position) { return *reinterpret_cast< ulong* >(mData + position); }

  uchar* mData;
  ulong mBits; // read ahead, or not written yet
  int mBitCount;
  uint mPosition; // bytes
  EMode mMode;
  uint mSize;
  rstl::vector< uchar > mBuffer; // empty when the data is someone else's
};
CHECK_SIZEOF(CAnimBitStream, 0x30);

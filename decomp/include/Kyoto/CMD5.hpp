#pragma once

#include "rstl/auto_ptr.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// A finished MD5 digest.
class CMD5 {
public:
  CMD5(const uchar* digest);
  CMD5(CInputStream& in);

  void PutTo(COutputStream& out) const;
  // The game compares it as two numbers.
  bool operator!=(const CMD5& other) const;
  inline const uchar* GetDigest() const { return mDigest; }

  static CMD5 FromNullTerminatedString(const char* str);

private:
  alignas(8) uchar mDigest[16];
};
CHECK_SIZEOF(CMD5, 0x10);

// Works a digest out (RFC 1321).
class CBuildMD5 {
public:
  // Told how far a long digest has come.
  class ICallBack {
  public:
    virtual ~ICallBack() {}
    virtual bool operator()(const ulong& bytesDone) const { return true; }
    virtual uint modulus() const { return 0x8000000; } // bytes between two calls
  };

  CBuildMD5();
  CBuildMD5(const char* str);
  CBuildMD5(const void* data, size_t len, const ICallBack& callback);
  CBuildMD5(CInputStream& in, int len, const ICallBack& callback);

  void update(const void* data, uint len, const ICallBack& callback);
  // len -1 reads the stream to its end.
  void update(CInputStream& in, int len, const ICallBack& callback);
  void finalize();

  rstl::auto_ptr< unsigned char > raw_digest() const;
  rstl::auto_ptr< char > hex_digest() const;
  // The digest's last bytes, as a big-endian number.
  ulong digest_u64() const;
  uint digest_u32() const;
  CMD5 digest_md5() const;
  void raw_digest_u32(uint* digest) const;
  const ulong& bytes_done() const;

private:
  void init();
  void transform(const uchar* block);

  uint mState[4];
  uint mBitCount[2];
  uchar mBuffer[64];
  alignas(8) uchar mDigest[16];
  bool mFinalized;
  uint mBytesSinceCallback;
  ulong mBytesDone;

  friend struct SBuildMD5Layout;
};

struct SBuildMD5Layout {
  CHECK_OFFSETOF(CBuildMD5, mBuffer, 0x18);
  CHECK_OFFSETOF(CBuildMD5, mDigest, 0x58);
  CHECK_OFFSETOF(CBuildMD5, mFinalized, 0x68);
  CHECK_OFFSETOF(CBuildMD5, mBytesDone, 0x70);
};
CHECK_SIZEOF(CBuildMD5, 0x78);

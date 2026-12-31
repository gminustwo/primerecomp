#include "Kyoto/CMD5.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/new.hpp"

extern "C" {
void* memcpy(void* dest, const void* src, size_t len);
size_t strlen(const char* str);
int sprintf(char* dest, const char* format, ...);
}

static uchar sPadding[64] = {0x80};

CBuildMD5::CBuildMD5(const char* str)
: mFinalized(false), mBytesSinceCallback(0), mBytesDone(0) {
  init();
  update(str, uint(strlen(str)), ICallBack());
  finalize();
}

void CBuildMD5::init() {
  mBitCount[0] = 0;
  mBitCount[1] = 0;
  mState[0] = 0x67452301;
  mState[1] = 0xefcdab89;
  mState[2] = 0x98badcfe;
  mState[3] = 0x10325476;
}

void CBuildMD5::update(const void* data, uint len, const ICallBack& callback) {
  const uchar* input = static_cast< const uchar* >(data);
  uint index = (mBitCount[0] >> 3) & 63;
  mBitCount[0] += len << 3;
  if (mBitCount[0] < len << 3) {
    ++mBitCount[1];
  }
  mBitCount[1] += len >> 29;

  const uint space = 64 - index;
  uint done = 0;
  if (len >= space) {
    memcpy(mBuffer + index, input, space);
    transform(mBuffer);
    mBytesSinceCallback += 64;
    for (done = space; done + 63 < len; done += 64) {
      transform(input + done);
      mBytesSinceCallback += 64;
      if (mBytesSinceCallback > callback.modulus()) {
        const uint bytes = mBytesSinceCallback;
        mBytesSinceCallback = 0;
        mBytesDone += bytes;
        callback(mBytesDone);
      }
    }
    index = 0;
  }
  memcpy(mBuffer + index, input + done, len - done);
}

void CBuildMD5::finalize() {
  const uint bits[2] = {mBitCount[0], mBitCount[1]};
  const uint index = (mBitCount[0] >> 3) & 63;
  update(sPadding, index < 56 ? 56 - index : 120 - index, ICallBack());
  update(bits, sizeof(bits), ICallBack());
  memcpy(mDigest, mState, sizeof(mDigest));
  mBuffer[0] = 0; // all that is wiped
  mFinalized = true;
}

CBuildMD5::CBuildMD5(const void* data, size_t len, const ICallBack& callback)
: mFinalized(false), mBytesSinceCallback(0), mBytesDone(0) {
  init();
  const uchar* input = static_cast< const uchar* >(data);
  while (len != 0) {
    const size_t count = len < 0x1000000 ? len : 0x1000000;
    update(input, uint(count), callback);
    input += count;
    len -= count;
  }
  finalize();
}

CBuildMD5::CBuildMD5() : mFinalized(false), mBytesSinceCallback(0), mBytesDone(0) { init(); }

CBuildMD5::CBuildMD5(CInputStream& in, int len, const ICallBack& callback)
: mFinalized(false), mBytesSinceCallback(0), mBytesDone(0) {
  init();
  update(in, len, callback);
  finalize();
}

void CBuildMD5::update(CInputStream& in, int len, const ICallBack& callback) {
  uchar buf[64];
  int done = 0;
  while (len == -1 || done < len) {
    const int want = len == -1 || len - done > 64 ? 64 : len - done;
    const uint count = uint(in.ReadBytes(buf, want));
    if (count == 0) {
      break;
    }
    done += count;
    update(buf, count, callback);
  }
}

static inline uint RotateLeft(uint value, int bits) { return value << bits | value >> (32 - bits); }
static inline uint F(uint x, uint y, uint z) { return (x & y) | (~x & z); }
static inline uint G(uint x, uint y, uint z) { return (x & z) | (y & ~z); }
static inline uint H(uint x, uint y, uint z) { return x ^ y ^ z; }
static inline uint I(uint x, uint y, uint z) { return y ^ (x | ~z); }

#define STEP(fn, a, b, c, d, word, bits, add)                                                      \
  a = RotateLeft(a + fn(b, c, d) + (word) + (add), bits) + b
#define ROUND(fn, w0, w1, w2, w3, s0, s1, s2, s3, a0, a1, a2, a3)                                  \
  STEP(fn, a, b, c, d, x[w0], s0, a0);                                                             \
  STEP(fn, d, a, b, c, x[w1], s1, a1);                                                             \
  STEP(fn, c, d, a, b, x[w2], s2, a2);                                                             \
  STEP(fn, b, c, d, a, x[w3], s3, a3)

void CBuildMD5::transform(const uchar* block) {
  uint x[16];
  for (int i = 0; i < 16; ++i) {
    x[i] = reinterpret_cast< const uint* >(block)[i];
  }
  uint a = mState[0];
  uint b = mState[1];
  uint c = mState[2];
  uint d = mState[3];

  ROUND(F, 0, 1, 2, 3, 7, 12, 17, 22, 0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee);
  ROUND(F, 4, 5, 6, 7, 7, 12, 17, 22, 0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501);
  ROUND(F, 8, 9, 10, 11, 7, 12, 17, 22, 0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be);
  ROUND(F, 12, 13, 14, 15, 7, 12, 17, 22, 0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821);

  ROUND(G, 1, 6, 11, 0, 5, 9, 14, 20, 0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa);
  ROUND(G, 5, 10, 15, 4, 5, 9, 14, 20, 0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8);
  ROUND(G, 9, 14, 3, 8, 5, 9, 14, 20, 0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed);
  ROUND(G, 13, 2, 7, 12, 5, 9, 14, 20, 0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a);

  ROUND(H, 5, 8, 11, 14, 4, 11, 16, 23, 0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c);
  ROUND(H, 1, 4, 7, 10, 4, 11, 16, 23, 0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70);
  ROUND(H, 13, 0, 3, 6, 4, 11, 16, 23, 0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05);
  ROUND(H, 9, 12, 15, 2, 4, 11, 16, 23, 0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665);

  ROUND(I, 0, 7, 14, 5, 6, 10, 15, 21, 0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039);
  ROUND(I, 12, 3, 10, 1, 6, 10, 15, 21, 0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1);
  ROUND(I, 8, 15, 6, 13, 6, 10, 15, 21, 0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1);
  ROUND(I, 4, 11, 2, 9, 6, 10, 15, 21, 0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391);

  mState[0] += a;
  mState[1] += b;
  mState[2] += c;
  mState[3] += d;
}

rstl::auto_ptr< unsigned char > CBuildMD5::raw_digest() const {
  rstl::auto_ptr< unsigned char > digest(new ("NA", nullptr) uchar[sizeof(mDigest)]);
  if (mFinalized) {
    memcpy(digest.get(), mDigest, sizeof(mDigest));
  } else {
    __builtin_memset(digest.get(), 0, sizeof(mDigest));
  }
  return digest;
}

ulong CBuildMD5::digest_u64() const {
  return mFinalized ? __builtin_bswap64(reinterpret_cast< const ulong* >(mDigest)[1]) : 0;
}

uint CBuildMD5::digest_u32() const {
  return mFinalized ? __builtin_bswap32(reinterpret_cast< const uint* >(mDigest)[3]) : 0;
}

CMD5 CBuildMD5::digest_md5() const { return CMD5(mDigest); }

void CBuildMD5::raw_digest_u32(uint* digest) const {
  if (mFinalized) {
    for (int i = 0; i < 4; ++i) {
      digest[i] = __builtin_bswap32(reinterpret_cast< const uint* >(mDigest)[i]);
    }
  }
}

rstl::auto_ptr< char > CBuildMD5::hex_digest() const {
  rstl::auto_ptr< char > text(new ("NA", nullptr) char[33]);
  if (mFinalized) {
    for (int i = 0; i < 16; ++i) {
      sprintf(text.get() + i * 2, "%02x", mDigest[i]);
    }
  } else {
    memcpy(text.get(), "<-- MD5 digest not finalized -->", 32);
  }
  text.get()[32] = '\0';
  return text;
}

const ulong& CBuildMD5::bytes_done() const { return mBytesDone; }

CMD5::CMD5(const uchar* digest) { memcpy(mDigest, digest, sizeof(mDigest)); }

CMD5::CMD5(CInputStream& in) { in.ReadBytes(mDigest, sizeof(mDigest)); }

void CMD5::PutTo(COutputStream& out) const { out.Put(mDigest, sizeof(mDigest)); }

bool CMD5::operator!=(const CMD5& other) const {
  const ulong* a = reinterpret_cast< const ulong* >(mDigest);
  const ulong* b = reinterpret_cast< const ulong* >(other.mDigest);
  return a[0] != b[0] || a[1] != b[1];
}

CMD5 CMD5::FromNullTerminatedString(const char* str) { return CBuildMD5(str).digest_md5(); }

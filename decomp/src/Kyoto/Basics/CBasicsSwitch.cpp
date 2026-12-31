#include "Kyoto/Basics/CBasics.hpp"

#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/Basics/RAssert.hpp"

extern "C" void* memset(void* dest, int value, size_t len);

static bool sInitialized;

bool CBasics::Init() {
  if (!sInitialized) {
    rs_register_error_handlers();
    CStopwatch::InitGlobalTimer();
    sInitialized = true;
  }
  return true;
}

void CBasics::Shutdown() {}

// The three copies differ on the consoles whose caches have to be told what was written.
static inline void Copy(void* dest, const void* src, size_t len) {
  uchar* out = static_cast< uchar* >(dest);
  const uchar* in = static_cast< const uchar* >(src);
  if (len > 96 && (in < out || size_t(in - out) > 96)) {
    const uint offset = uint(reinterpret_cast< size_t >(out) & 7);
    if (offset != 0) {
      // Up to three bytes too many, which are written again.
      const size_t head = 8 - offset;
      const uint count = (8 - offset + 3) / 4;
      for (uint i = 0; i < count; ++i) {
        reinterpret_cast< uint* >(out)[i] = reinterpret_cast< const uint* >(in)[i];
      }
      out += head;
      in += head;
      len -= head;
    }

    const uint blocks = uint(len) & ~31u;
    if ((reinterpret_cast< size_t >(in) & 3) != 0) {
      for (uint i = 0; i < blocks; i += 32) {
        reinterpret_cast< uint* >(out)[0] = reinterpret_cast< const uint* >(in)[0];
        reinterpret_cast< uint* >(out)[1] = reinterpret_cast< const uint* >(in)[1];
        reinterpret_cast< uint* >(out)[2] = reinterpret_cast< const uint* >(in)[2];
        reinterpret_cast< uint* >(out)[3] = reinterpret_cast< const uint* >(in)[3];
        reinterpret_cast< uint* >(out)[4] = reinterpret_cast< const uint* >(in)[4];
        reinterpret_cast< uint* >(out)[5] = reinterpret_cast< const uint* >(in)[5];
        reinterpret_cast< uint* >(out)[6] = reinterpret_cast< const uint* >(in)[6];
        reinterpret_cast< uint* >(out)[7] = reinterpret_cast< const uint* >(in)[7];
        in += 32;
        out += 32;
      }
    } else {
      for (uint i = 0; i < blocks; i += 32) {
        reinterpret_cast< ulong* >(out)[0] = reinterpret_cast< const ulong* >(in)[0];
        reinterpret_cast< ulong* >(out)[1] = reinterpret_cast< const ulong* >(in)[1];
        reinterpret_cast< ulong* >(out)[2] = reinterpret_cast< const ulong* >(in)[2];
        reinterpret_cast< ulong* >(out)[3] = reinterpret_cast< const ulong* >(in)[3];
        in += 32;
        out += 32;
      }
    }
    len -= blocks;
  }

  if (len != 0) {
    for (uint rest = uint(len); rest != 0; --rest) {
      *out++ = *in++;
    }
  }
}

void CBasics::FastMemCopy(void* dest, const void* src, size_t len) { Copy(dest, src, len); }

void CBasics::FastMemCopyAndFlush(void* dest, const void* src, size_t len) {
  Copy(dest, src, len);
}

void CBasics::FastMemCopyAndStore(void* dest, const void* src, size_t len) {
  Copy(dest, src, len);
}

void CBasics::FastMemSet(void* dest, int value, size_t len) {
  if (len < 32) {
    memset(dest, value, len);
    return;
  }
  const uint word = value | value << 8 | value << 16 | value << 24;
  const ulong pattern = ulong(word) << 32 | word;
  const size_t address = reinterpret_cast< size_t >(dest);
  if (((address | len) & 31) == 0) {
    ulong* out = static_cast< ulong* >(dest);
    for (; len != 0; len -= 32) {
      out[0] = pattern;
      out[1] = pattern;
      out[2] = pattern;
      out[3] = pattern;
      out += 4;
    }
    return;
  }
  const size_t begin = (address + 31) & ~31ul;
  const size_t head = begin - address;
  if (head != 0) {
    memset(dest, value, head);
  }
  len -= head;
  const size_t blocks = len & ~31ul;
  ulong* out = reinterpret_cast< ulong* >(begin);
  for (size_t i = blocks; i != 0; i -= 32) {
    out[0] = pattern;
    out[1] = pattern;
    out[2] = pattern;
    out[3] = pattern;
    out += 4;
  }
  const uint tail = uint(len - blocks);
  if (tail != 0) {
    memset(reinterpret_cast< void* >(begin + blocks), value, tail);
  }
}

void CBasics::FastZeroMemory(void* dest, size_t len) { memset(dest, 0, len); }

void CBasics::FastMemZero32ByteBlocks(void* dest, int len) { memset(dest, 0, len); }

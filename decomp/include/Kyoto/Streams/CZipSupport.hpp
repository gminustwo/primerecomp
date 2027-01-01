#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "types.h"

// zlib 1.2.3's interface, as far as the game's own code uses it.
struct z_stream {
  const void* next_in;
  uint avail_in;
  ulong total_in;
  void* next_out;
  uint avail_out;
  ulong total_out;
  const char* msg;
  void* state;
  void* (*zalloc)(void*, uint, uint);
  void (*zfree)(void*, void*);
  void* opaque;
  int data_type;
  ulong adler;
  ulong reserved;
};
CHECK_SIZEOF(z_stream, 0x70);

#define ZLIB_VERSION "1.2.3"
enum { Z_OK = 0, Z_STREAM_END = 1 };
enum { Z_NO_FLUSH = 0, Z_FINISH = 4 };
enum { Z_BEST_COMPRESSION = 9 };

extern "C" {
int inflateInit_(z_stream* stream, const char* version, int size);
int inflate(z_stream* stream, int flush);
int inflateEnd(z_stream* stream);
int deflateInit_(z_stream* stream, int level, const char* version, int size);
int deflate(z_stream* stream, int flush);
}

class CZipSupport {
public:
  static void* Alloc(void*, uint count, uint size);
  static void Free(void*, void* ptr);

  static bool InflateMemory(const void* in, uint inLen, void* out, uint& outLen);
  static void* AllocAndInflateMemory(const void* in, uint inLen, uint* outLen);
  static void DeflateMemory(const void* in, uint inLen, void* out, uint& outLen);
};

// Name is a guess: what the streams' and zlib's pooled memory is counted under.
static const IAllocator::ECategory kPooledStreamCategory = IAllocator::ECategory(0x23);

#include "Kyoto/Streams/CZipSupport.hpp"

#include "Kyoto/Alloc/CMemory.hpp"

static inline void UsePooledMemory(z_stream& stream) {
  stream.zalloc = CZipSupport::Alloc;
  stream.zfree = CZipSupport::Free;
  stream.opaque = nullptr;
}

void* CZipSupport::Alloc(void*, uint count, uint size) {
  return CMemoryPooled::AllocPooled(size * count, false, kPooledStreamCategory, nullptr);
}

void CZipSupport::Free(void*, void* ptr) { CMemoryPooled::FreePooled(ptr); }

bool CZipSupport::InflateMemory(const void* in, uint inLen, void* out, uint& outLen) {
  z_stream stream;
  stream.next_in = in;
  stream.avail_in = inLen;
  UsePooledMemory(stream);
  int result = inflateInit_(&stream, ZLIB_VERSION, sizeof(stream));
  stream.next_out = out;
  stream.avail_out = outLen;
  while (result != Z_STREAM_END) {
    result = inflate(&stream, Z_NO_FLUSH);
  }
  outLen = uint(stream.total_out);
  inflateEnd(&stream);
  return true;
}

// The data starts with its unpacked size, big-endian.
void* CZipSupport::AllocAndInflateMemory(const void* in, uint inLen, uint* outLen) {
  const uint* size = static_cast< const uint* >(in);
  uint unpackedLen = __builtin_bswap32(*size);
  void* out = CMemory::Alloc(unpackedLen, IAllocator::EHint(2), IAllocator::EScope(1), 4, "NA", "char");
  InflateMemory(size + 1, inLen - sizeof(uint), out, unpackedLen);
  if (outLen != nullptr) {
    *outLen = unpackedLen;
  }
  return out;
}

void CZipSupport::DeflateMemory(const void* in, uint inLen, void* out, uint& outLen) {
  z_stream stream;
  UsePooledMemory(stream);
  deflateInit_(&stream, Z_BEST_COMPRESSION, ZLIB_VERSION, sizeof(stream));
  stream.next_in = in;
  stream.avail_in = inLen;
  stream.next_out = out;
  stream.avail_out = outLen;
  deflate(&stream, Z_FINISH);
  outLen = uint(stream.total_out);
}

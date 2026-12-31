#include "Kyoto/Streams/CZipInputStream.hpp"

#include "rstl/new.hpp"

static const size_t kCompBufSize = 0x1000;

static inline void* AllocPooled(size_t len) {
  return CMemoryPooled::AllocPooled(len, false, kPooledStreamCategory, nullptr);
}

CZipInputStream::CZipInputStream(CInputStream& in, uint, uint)
: CInputStream(kUDPB_Yes), mStream(in), mCompBuf(static_cast< uchar* >(AllocPooled(kCompBufSize))) {
  mZStream.reset(new (AllocPooled(sizeof(z_stream))) z_stream());
  mZStream->next_in = mCompBuf.get();
  mZStream->avail_in = 0;
  mZStream->zalloc = CZipSupport::Alloc;
  mZStream->zfree = CZipSupport::Free;
  mZStream->opaque = nullptr;
  inflateInit_(mZStream.get(), ZLIB_VERSION, sizeof(z_stream));
}

CZipInputStream::~CZipInputStream() { inflateEnd(mZStream.get()); }

size_t CZipInputStream::Read(void* dest, size_t len) {
  mZStream->next_out = dest;
  mZStream->avail_out = uint(len);
  if (mZStream->avail_in == 0) {
    mZStream->avail_in = uint(mStream.ReadBytes(mCompBuf.get(), kCompBufSize));
    mZStream->next_in = mCompBuf.get();
  }
  const int result = inflate(mZStream.get(), Z_NO_FLUSH);
  if (result != Z_OK && result != Z_STREAM_END) {
    ThrowException(kException_StreamError, "CInputStream::kException_StreamError");
  }
  return len - mZStream->avail_out;
}

size_t CZipInputStream::Peek(void*, size_t) { return 0; }

bool CZipInputStream::SkipBytes(size_t) { return false; }

#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/CZipSupport.hpp"
#include "rstl/single_ptr.hpp"

// Unpacks another stream. Unlike the GameCube game's it doesn't own that stream.
class CZipInputStream : public CInputStream {
public:
  CZipInputStream(CInputStream& in, uint, uint);
  ~CZipInputStream() override;
  size_t Read(void* dest, size_t len) override;
  size_t Peek(void* dest, size_t len) override;
  bool SkipBytes(size_t len) override;

private:
  // Name is a guess.
  struct SPooledTraits {
    template < typename T >
    void delete_ptr(T* ptr) const { CMemoryPooled::FreePooled(ptr); }
  };

  CInputStream& mStream;
  rstl::single_ptr< uchar, SPooledTraits > mCompBuf;
  rstl::single_ptr< z_stream, SPooledTraits > mZStream;
};
CHECK_SIZEOF(CZipInputStream, 0x58);

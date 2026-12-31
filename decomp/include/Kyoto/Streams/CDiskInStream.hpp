#pragma once

#include "Kyoto/IFileBase.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"

// Reads a file, blockLen bytes at a time.
class CDiskInStream : public CInputStream {
public:
  CDiskInStream(const rstl::string& name, size_t blockLen);
  ~CDiskInStream() override;
  size_t Read(void* dest, size_t len) override;
  size_t Peek(void* dest, size_t len) override;
  bool SkipBytes(size_t len) override;
  virtual size_t GetFileSize() const;

private:
  rstl::single_ptr< IFileBase > mFile;
};
CHECK_SIZEOF(CDiskInStream, 0x48);

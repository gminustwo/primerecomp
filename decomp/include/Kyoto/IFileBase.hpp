#pragma once

#include "rstl/ncrc_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CFileSystemRequest;

// An open file.
class IFileBase {
public:
  enum ESeekOrigin { kSO_Set, kSO_Cur, kSO_End };
  enum EPriority { kPR_Default };

  virtual ~IFileBase() {}
  virtual bool IsOpen() const = 0;
  virtual bool Close() = 0;
  virtual rstl::string GetFileName() const = 0;
  virtual size_t GetFileSize() const = 0;
  virtual size_t GetFilePosition() const = 0;
  virtual int GetReadAlignment() const = 0;
  virtual int GetWriteAlignment() const = 0;
  virtual size_t Read(void* dest, size_t len) = 0;
  virtual size_t Write(const void* src, size_t len) = 0;
  virtual rstl::ncrc_ptr< CFileSystemRequest > AsyncRead(void* dest, size_t len, ESeekOrigin origin,
                                                         long offset, EPriority priority) = 0;
  virtual bool Seek(ESeekOrigin origin, long offset) = 0;
  virtual size_t SeekRead(void* dest, size_t len, ESeekOrigin origin, long offset) = 0;
  virtual void SeekWrite(const void* src, size_t len, ESeekOrigin origin, long offset) = 0;
  virtual bool FlushToDisk() = 0;
};

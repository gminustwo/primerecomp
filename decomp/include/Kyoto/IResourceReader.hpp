#pragma once

#include "Kyoto/IFileBase.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CFileSystemRequest;

// Reads one resource from wherever it is. The table is that of CPakFileReader, the only one there is.
class IResourceReader {
public:
  virtual ~IResourceReader() {}
  virtual rstl::ncrc_ptr< CFileSystemRequest > AsyncSeekReadPrio(void* dest, size_t len,
                                                                 IFileBase::ESeekOrigin origin, long offset,
                                                                 IFileBase::EPriority priority) = 0;
  virtual rstl::ncrc_ptr< CFileSystemRequest > AsyncSeekRead(void* dest, size_t len,
                                                             IFileBase::ESeekOrigin origin, long offset) = 0;
  virtual rstl::ncrc_ptr< CFileSystemRequest > AsyncRead(void* dest, size_t len) = 0;
  virtual size_t SyncSeekRead(void* dest, size_t len, IFileBase::ESeekOrigin origin, long offset) = 0;
  virtual size_t GetResourceOffset() const = 0;
  virtual size_t GetResourceUncompressedSize() const = 0;
  virtual size_t GetResourceCompressedSize() const = 0;
  virtual const uchar* GetMetaData() const = 0;
  virtual size_t GetMetaDataSize() const = 0;
  virtual size_t GetReadAlignment() const = 0;
  virtual IFileBase::EPriority GetDefaultPriority() const = 0;
};

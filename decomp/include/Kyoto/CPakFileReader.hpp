#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/FileSystem/CGameFile.hpp"
#include "Kyoto/IResourceReader.hpp"
#include "rstl/single_ptr.hpp"

// Reads one resource of a pak file, through a file handle of its own. The names of the fields are guesses.
class CPakFileReader : public IResourceReader {
public:
  CPakFileReader(const rstl::string& path, ulong offset, ulong size, ulong compressedSize,
                 IFileBase::EPriority priority, const uchar* metaData, ulong metaDataSize);
  ~CPakFileReader() override;
  rstl::ncrc_ptr< CFileSystemRequest > AsyncSeekReadPrio(void* dest, size_t len, IFileBase::ESeekOrigin origin,
                                                         long offset, IFileBase::EPriority priority) override;
  rstl::ncrc_ptr< CFileSystemRequest > AsyncSeekRead(void* dest, size_t len, IFileBase::ESeekOrigin origin,
                                                     long offset) override;
  // Always from the start of the resource.
  rstl::ncrc_ptr< CFileSystemRequest > AsyncRead(void* dest, size_t len) override;
  size_t SyncSeekRead(void* dest, size_t len, IFileBase::ESeekOrigin origin, long offset) override;
  size_t GetResourceOffset() const override;
  size_t GetResourceUncompressedSize() const override;
  size_t GetResourceCompressedSize() const override;
  const uchar* GetMetaData() const override;
  size_t GetMetaDataSize() const override;
  size_t GetReadAlignment() const override;
  IFileBase::EPriority GetDefaultPriority() const override;

  // From the start of the resource; from the end isn't supported: that is the start as well.
  long GetSeekOffset(IFileBase::ESeekOrigin origin, long offset) const;

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(35), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  struct SPooledTraits {
    template < typename T >
    void delete_ptr(T* ptr) const {
      CMemoryPooled::FreePooled(ptr);
    }
  };

  rstl::single_ptr< CGameFile > mFile;
  IFileBase::EPriority mPriority;
  ulong mOffset;
  ulong mSize;
  ulong mCompressedSize;
  rstl::single_ptr< uchar, SPooledTraits > mMetaData;
  ulong mMetaDataSize;
};
CHECK_SIZEOF(CPakFileReader, 0x40);

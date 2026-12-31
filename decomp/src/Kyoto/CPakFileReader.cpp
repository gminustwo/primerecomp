#include "Kyoto/CPakFileReader.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Basics/CFileBasics.hpp"
#include "Kyoto/FileSystem/CFileSystemRequest.hpp"

CPakFileReader::CPakFileReader(const rstl::string& path, ulong offset, ulong size, ulong compressedSize,
                               IFileBase::EPriority priority, const uchar* metaData, ulong metaDataSize)
: mFile(CFileBasics::GetInputFile(path, IAllocator::EHint(0)))
, mPriority(priority)
, mOffset(offset)
, mSize(size)
, mCompressedSize(compressedSize)
, mMetaDataSize(metaDataSize) {
  if (metaData != nullptr && metaDataSize != 0) {
    mMetaData.reset(static_cast< uchar* >(
        CMemoryPooled::AllocPooled(metaDataSize, false, IAllocator::ECategory(35), nullptr)));
    CBasics::FastMemCopy(mMetaData.get(), metaData, metaDataSize);
  }
}

CPakFileReader::~CPakFileReader() {}

rstl::ncrc_ptr< CFileSystemRequest > CPakFileReader::AsyncSeekReadPrio(void* dest, size_t len,
                                                                       IFileBase::ESeekOrigin origin, long offset,
                                                                       IFileBase::EPriority priority) {
  return mFile->AsyncRead(dest, len, IFileBase::kSO_Set, long(mOffset) + GetSeekOffset(origin, offset), priority);
}

long CPakFileReader::GetSeekOffset(IFileBase::ESeekOrigin origin, long offset) const {
  switch (origin) {
  case IFileBase::kSO_Set:
    return offset;
  case IFileBase::kSO_Cur:
    return long(GetResourceOffset()) + offset;
  default:
    return 0;
  }
}

rstl::ncrc_ptr< CFileSystemRequest > CPakFileReader::AsyncSeekRead(void* dest, size_t len,
                                                                   IFileBase::ESeekOrigin origin, long offset) {
  return mFile->AsyncRead(dest, len, IFileBase::kSO_Set, long(mOffset) + GetSeekOffset(origin, offset), mPriority);
}

rstl::ncrc_ptr< CFileSystemRequest > CPakFileReader::AsyncRead(void* dest, size_t len) {
  return mFile->AsyncRead(dest, len, IFileBase::kSO_Set, long(mOffset), mPriority);
}

size_t CPakFileReader::SyncSeekRead(void* dest, size_t len, IFileBase::ESeekOrigin origin, long offset) {
  return mFile->SeekRead(dest, len, IFileBase::kSO_Set, long(mOffset) + GetSeekOffset(origin, offset));
}

size_t CPakFileReader::GetResourceOffset() const { return mFile->GetFilePosition() - mOffset; }
size_t CPakFileReader::GetResourceUncompressedSize() const { return mSize; }
size_t CPakFileReader::GetResourceCompressedSize() const { return mCompressedSize; }
const uchar* CPakFileReader::GetMetaData() const { return mMetaData.get(); }
size_t CPakFileReader::GetMetaDataSize() const { return mMetaDataSize; }
size_t CPakFileReader::GetReadAlignment() const { return size_t(long(mFile->GetReadAlignment())); }
IFileBase::EPriority CPakFileReader::GetDefaultPriority() const { return mPriority; }

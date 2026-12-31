#include "Kyoto/Streams/CDiskInStream.hpp"

#include "Kyoto/Basics/CFileBasics.hpp"
#include "Kyoto/FileSystem/CGameFile.hpp"

CDiskInStream::CDiskInStream(const rstl::string& name, size_t blockLen)
: CInputStream(blockLen, IAllocator::kHI_None)
, mFile(CFileBasics::GetInputFile(name, IAllocator::kHI_None)) {}

CDiskInStream::~CDiskInStream() { mFile.reset(); }

size_t CDiskInStream::Read(void* dest, size_t len) { return mFile->Read(dest, len); }

size_t CDiskInStream::Peek(void* dest, size_t len) {
  const size_t position = mFile->GetFilePosition();
  const size_t count = mFile->Read(dest, len);
  mFile->Seek(IFileBase::kSO_Set, position);
  return count;
}

bool CDiskInStream::SkipBytes(size_t len) {
  return mFile->Seek(IFileBase::kSO_Set, mFile->GetFilePosition() + len);
}

size_t CDiskInStream::GetFileSize() const { return mFile->GetFileSize(); }

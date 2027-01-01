#include "Kyoto/FileSystem/CFSDirectory.hpp"

#include "Kyoto/FileSystem/NFSPlatform.hpp"

CFSDirectory::CFSDirectory(const ulong& handle)
: CFSEntry(handle), mMode(NGameFile::EDirMode(-1)), mIndex(0) {}

NGameFile::EResult CFSDirectory::Read(ulong* count, NGameFile::SFSDirEntry* entries,
                                      ulong maxCount, ulong index, NGameFile::EDirMode mode) {
  NGameFile::EResult result = ValidateMode(mode);
  if (result != NGameFile::kR_Success) {
    return result;
  }
  void* handle = GetSystemHandle();
  if (mIndex > index) {
    NFSPlatform::close_directory(handle);
    NFSPlatform::open_directory(handle, GetPath(), mMode);
    mIndex = 0;
  }
  while (mIndex < index) {
    result = NFSPlatform::read_directory(count, entries, handle, GetPath(), mMode, 1);
    mIndex += *count;
    if (result != NGameFile::kR_Success || *count == 0) {
      break;
    }
  }
  result = NFSPlatform::read_directory(count, entries, handle, GetPath(), mMode, maxCount);
  if (result == NGameFile::kR_Success) {
    result = *count == 0 ? NGameFile::kR_EndOfFile : NGameFile::kR_Success;
  }
  mIndex += *count;
  return result;
}

NGameFile::EResult CFSDirectory::ValidateMode(NGameFile::EDirMode mode) {
  if (mMode == mode) {
    return NGameFile::kR_Success;
  }
  Close();
  mMode = mode;
  return Open();
}

NGameFile::EResult CFSDirectory::GetEntryCount(ulong* count, NGameFile::EDirMode mode) {
  NGameFile::EResult result = ValidateMode(mode);
  if (result != NGameFile::kR_Success) {
    return result;
  }
  void* handle = GetSystemHandle();
  return NFSPlatform::get_directory_entry_count(count, handle, GetPath(), mMode);
}

CFSDirectoryWritable::CFSDirectoryWritable(const ulong& handle) : CFSDirectory(handle) {}

NGameFile::EResult CFSDirectoryWritable::Open() {
  bool exists = false;
  NGameFile::EResult result = NFSPlatform::get_path_exists(&exists, GetPath());
  if (result != NGameFile::kR_Success) {
    return result;
  }
  if (!exists) {
    result = NFSPlatform::create_entry_recursively(GetPath(), NGameFile::kET_Directory);
    if (result != NGameFile::kR_Success) {
      return result;
    }
  }
  mIndex = 0;
  void* handle = GetSystemHandle();
  return NFSPlatform::open_directory(handle, GetPath(), mMode);
}

void CFSDirectoryWritable::Close() { NFSPlatform::close_directory(GetSystemHandle()); }

CFSDirectoryReadOnly::CFSDirectoryReadOnly(const ulong& handle) : CFSDirectory(handle) {}

NGameFile::EResult CFSDirectoryReadOnly::Open() {
  mIndex = 0;
  void* handle = GetSystemHandle();
  return NFSPlatform::open_directory(handle, GetPath(), mMode);
}

void CFSDirectoryReadOnly::Close() { NFSPlatform::close_directory(GetSystemHandle()); }

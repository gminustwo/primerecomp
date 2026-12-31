#include "Kyoto/FileSystem/NFSPlatform.hpp"

#include "nn/fs.hpp"
#include "rstl/algorithm.hpp"

extern "C" {
size_t strcspn(const char* str, const char* set);
char* strncpy(char* dest, const char* src, size_t len);
size_t strspn(const char* str, const char* set);
}

namespace {

enum { kMaxPath = 0x300 };
const char kSeparators[] = "/\\:";

} // namespace

static NGameFile::EResult Translate(nn::Result result) {
  if (result.IsSuccess()) {
    return NGameFile::kR_Success;
  }
  switch (result.GetDescription()) {
  case 1:
  case 1001:
    return NGameFile::kR_NotFound;
  case 2:
  case 60:
    return NGameFile::kR_AlreadyExists;
  case 7:
    return NGameFile::kR_Locked;
  case 8:
    return NGameFile::kR_NotEmpty;
  case 13:
  case 5000:
    return NGameFile::kR_Changed;
  case 30:
    return NGameFile::kR_NoSpace;
  case 3001:
    return NGameFile::kR_NotImplemented;
  case 3005:
    return NGameFile::kR_OutOfRange;
  case 3200:
    return NGameFile::kR_NoMemory;
  case 4000:
  case 4241 ... 4245:
  case 4441 ... 4444:
  case 4701 ... 4704:
  case 4781:
    return NGameFile::kR_Invalid;
  case 4705:
    return NGameFile::kR_Unknown17;
  default:
    return NGameFile::kR_Error;
  }
}

namespace NFSPlatform {

NGameFile::EResult open_directory(void* handle, const rstl::string& path,
                                  NGameFile::EDirMode mode) {
  if (path.size() >= kMaxPath) {
    return NGameFile::kR_Invalid;
  }
  int osMode = nn::fs::OpenDirectoryMode_Directory;
  if (mode != NGameFile::kDM_Directories) {
    osMode = mode == NGameFile::kDM_Files
                 ? int(nn::fs::OpenDirectoryMode_File)
                 : nn::fs::OpenDirectoryMode_Directory | nn::fs::OpenDirectoryMode_File;
  }
  return Translate(nn::fs::OpenDirectory(static_cast< nn::fs::DirectoryHandle* >(handle),
                                         path.data(), osMode));
}

NGameFile::EResult read_directory(ulong* count, NGameFile::SFSDirEntry* entries, void* handle,
                                  const rstl::string& path, NGameFile::EDirMode mode,
                                  ulong maxCount) {
  nn::Result result;
  ulong read = 0;
  do {
    nn::fs::DirectoryEntry entry;
    long entryCount;
    result = nn::fs::ReadDirectory(&entryCount, &entry,
                                   *static_cast< nn::fs::DirectoryHandle* >(handle), 1);
    if (result.IsFailure() || entryCount < 1) {
      return Translate(result);
    }
    entries[read].mIsDirectory = entry.type == nn::fs::DirectoryEntryType_Directory;
    entries[read].mName = entry.name;
    ++read;
  } while (read < maxCount);
  *count = read;
  return Translate(result);
}

NGameFile::EResult get_directory_entry_count(ulong* count, void* handle, const rstl::string& path,
                                             NGameFile::EDirMode mode) {
  long entryCount;
  const nn::Result result = nn::fs::GetDirectoryEntryCount(
      &entryCount, *static_cast< nn::fs::DirectoryHandle* >(handle));
  *count = entryCount;
  return Translate(result);
}

NGameFile::EResult close_directory(void* handle) {
  nn::fs::CloseDirectory(*static_cast< nn::fs::DirectoryHandle* >(handle));
  return NGameFile::kR_Success;
}

NGameFile::EResult open_file(void* handle, const rstl::string& path, NGameFile::EFileMode mode) {
  if (path.size() >= kMaxPath) {
    return NGameFile::kR_Invalid;
  }
  nn::fs::FileHandle* file = static_cast< nn::fs::FileHandle* >(handle);
  int osMode = nn::fs::OpenMode_Read;
  switch (mode) {
  case NGameFile::kFM_Write:
  case NGameFile::kFM_ReadWrite:
    osMode = nn::fs::OpenMode_Write | nn::fs::OpenMode_AllowAppend;
    break;
  default:
    break;
  }
  nn::Result result = nn::fs::OpenFile(file, path.data(), osMode);
  if (mode == NGameFile::kFM_Write) {
    result = nn::fs::SetFileSize(*file, 0);
  }
  return Translate(result);
}

NGameFile::EResult read_file(ulong* readLen, void* handle, ulong offset, void* dest, ulong len) {
  const nn::fs::ReadOption option = {0};
  return Translate(nn::fs::ReadFile(readLen, *static_cast< nn::fs::FileHandle* >(handle), offset,
                                    dest, len, option));
}

NGameFile::EResult write_file(void* handle, ulong offset, const void* src, ulong len) {
  const nn::fs::WriteOption option = {0};
  return Translate(nn::fs::WriteFile(*static_cast< nn::fs::FileHandle* >(handle), offset, src, len,
                                     option));
}

NGameFile::EResult flush_file(void* handle) {
  return Translate(nn::fs::FlushFile(*static_cast< nn::fs::FileHandle* >(handle)));
}

NGameFile::EResult set_file_size(void* handle, ulong size) {
  return Translate(nn::fs::SetFileSize(*static_cast< nn::fs::FileHandle* >(handle), size));
}

NGameFile::EResult get_file_size(ulong* size, void* handle) {
  long fileSize;
  const nn::Result result =
      nn::fs::GetFileSize(&fileSize, *static_cast< nn::fs::FileHandle* >(handle));
  *size = fileSize;
  return Translate(result);
}

NGameFile::EResult close_file(void* handle) {
  nn::fs::CloseFile(*static_cast< nn::fs::FileHandle* >(handle));
  return NGameFile::kR_Success;
}

NGameFile::EResult delete_file(const rstl::string& path) {
  if (path.size() >= kMaxPath) {
    return NGameFile::kR_Invalid;
  }
  return Translate(nn::fs::DeleteFile(path.data()));
}

NGameFile::EResult delete_directory(const rstl::string& path) {
  if (path.size() >= kMaxPath) {
    return NGameFile::kR_Invalid;
  }
  return Translate(nn::fs::DeleteDirectory(path.data()));
}

NGameFile::EResult delete_directory_recursively(const rstl::string& path) {
  if (path.size() >= kMaxPath) {
    return NGameFile::kR_Invalid;
  }
  return Translate(nn::fs::DeleteDirectoryRecursively(path.data()));
}

NGameFile::EResult rename_file(const rstl::string& from, const rstl::string& to) {
  if (to.size() >= kMaxPath) {
    return NGameFile::kR_Invalid;
  }
  return Translate(nn::fs::RenameFile(from.data(), to.data()));
}

NGameFile::EResult rename_directory(const rstl::string& from, const rstl::string& to) {
  if (to.size() >= kMaxPath) {
    return NGameFile::kR_Invalid;
  }
  return Translate(nn::fs::RenameDirectory(from.data(), to.data()));
}

NGameFile::EResult flush_save_data(const rstl::string& path) {
  char name[kMaxPath];
  const char* str = path.data();
  const size_t len = rstl::min_val(strcspn(str, kSeparators), size_t(kMaxPath - 1));
  strncpy(name, str, len);
  name[len] = '\0';
  return Translate(nn::fs::Commit(name));
}

NGameFile::EResult get_entry_type(NGameFile::EEntryType* type, const rstl::string& path) {
  if (type == nullptr) {
    return NGameFile::kR_Error;
  }
  if (path.size() >= kMaxPath) {
    return NGameFile::kR_Invalid;
  }
  nn::fs::DirectoryEntryType osType;
  const nn::Result result = nn::fs::GetEntryType(&osType, path.data());
  *type = osType == nn::fs::DirectoryEntryType_Directory ? NGameFile::kET_Directory
                                                         : NGameFile::kET_File;
  return Translate(result);
}

NGameFile::EResult get_path_exists(bool* exists, const rstl::string& path) {
  if (exists == nullptr) {
    return NGameFile::kR_Error;
  }
  if (path.size() >= kMaxPath) {
    return NGameFile::kR_Invalid;
  }
  nn::fs::DirectoryEntryType osType;
  *exists = nn::fs::GetEntryType(&osType, path.data()).IsSuccess();
  return NGameFile::kR_Success;
}

// Not on this console.
NGameFile::EResult get_modified_time(long* time, const rstl::string& path) {
  if (time == nullptr) {
    return NGameFile::kR_Error;
  }
  if (path.size() >= kMaxPath) {
    return NGameFile::kR_Invalid;
  }
  *time = 0;
  return NGameFile::kR_Success;
}

static inline nn::Result IgnoreExisting(nn::Result result) {
  return result.GetDescription() == nn::fs::kResultPathAlreadyExists ? nn::Result() : result;
}

// How far the next part of a path goes, with the separators after it.
static inline size_t PartLength(const char* path, size_t maxLen) {
  const size_t nameLen = strcspn(path, kSeparators);
  return rstl::min_val(nameLen + strspn(path + nameLen, kSeparators), maxLen);
}

NGameFile::EResult create_entry_recursively(const rstl::string& path, NGameFile::EEntryType type) {
  if (path.size() >= kMaxPath) {
    return NGameFile::kR_Invalid;
  }
  nn::fs::DirectoryEntryType osType;
  const nn::Result found = nn::fs::GetEntryType(&osType, path.data());
  if (found.IsSuccess()) {
    return Translate(found);
  }
  char partial[kMaxPath];
  const size_t size = path.size();
  const char* str = path.data();
  size_t len = PartLength(str, kMaxPath - 1);
  strncpy(partial, str, len);
  partial[len] = '\0';
  while (len != size) {
    if (nn::fs::GetEntryType(&osType, partial).IsFailure()) {
      const nn::Result result = IgnoreExisting(nn::fs::CreateDirectory(partial));
      if (result.IsFailure()) {
        return Translate(result);
      }
    }
    const char* rest = path.data() + len;
    const size_t partLen = PartLength(rest, kMaxPath - 1 - len);
    strncpy(partial + len, rest, partLen);
    len += partLen;
    partial[len] = '\0';
  }
  return Translate(IgnoreExisting(type == NGameFile::kET_Directory
                                      ? nn::fs::CreateDirectory(partial)
                                      : nn::fs::CreateFile(partial, 0)));
}

} // namespace NFSPlatform

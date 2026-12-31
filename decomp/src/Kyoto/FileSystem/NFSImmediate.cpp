#include "Kyoto/FileSystem/NFSImmediate.hpp"

#include "Kyoto/FileSystem/CFSEntry.hpp"
#include "Kyoto/FileSystem/NFSPlatform.hpp"
#include "Kyoto/FileSystem/NFSUtility.hpp"

// The system's path, in memory of the caller's frame.
#define OS_PATH(path)                                                                             \
  rstl::string_l(NFSUtility::build_os_path(                                                       \
      static_cast< char* >(__builtin_alloca(NFSUtility::get_max_path_length())), path,           \
      NFSUtility::get_max_path_length()))

namespace NFSImmediate {

NGameFile::EResult open_directory(ulong handle, const rstl::string& path) {
  NFSUtility::add_ref_directory(handle, path);
  return NGameFile::kR_Success;
}

NGameFile::EResult read_directory(NGameFile::SFSDirEntry* entry, ulong handle, ulong index,
                                  NGameFile::EDirMode mode) {
  if (IFSDirectory* directory = NFSUtility::get_ref_directory(handle)) {
    ulong count;
    return directory->Read(&count, entry, 1, index, mode);
  }
  return NGameFile::kR_OutOfRange;
}

NGameFile::EResult get_directory_entry_count(ulong* count, ulong handle, NGameFile::EDirMode mode) {
  if (IFSDirectory* directory = NFSUtility::get_ref_directory(handle)) {
    return directory->GetEntryCount(count, mode);
  }
  return NGameFile::kR_OutOfRange;
}

NGameFile::EResult close_directory(ulong handle) {
  NFSUtility::del_ref_directory(handle);
  return NGameFile::kR_Success;
}

NGameFile::EResult open_file(ulong handle, const rstl::string& path) {
  NFSUtility::add_ref_file(handle, path);
  return NGameFile::kR_Success;
}

NGameFile::EResult read_file(ulong* readLen, ulong handle, ulong offset, void* dest, ulong len) {
  if (!NFSUtility::is_valid_read_size(handle, len)) {
    return NGameFile::kR_Invalid;
  }
  if (IFSFile* file = NFSUtility::get_ref_file(handle)) {
    return file->Read(readLen, offset, dest, len);
  }
  return NGameFile::kR_OutOfRange;
}

NGameFile::EResult write_file(ulong handle, ulong offset, const void* src, ulong len) {
  if (!NFSUtility::is_valid_write_size(handle, len)) {
    return NGameFile::kR_Invalid;
  }
  if (IFSFile* file = NFSUtility::get_ref_file(handle)) {
    return file->Write(offset, src, len);
  }
  return NGameFile::kR_OutOfRange;
}

NGameFile::EResult flush_file(ulong handle) {
  if (IFSFile* file = NFSUtility::get_ref_file(handle)) {
    return file->Flush();
  }
  return NGameFile::kR_OutOfRange;
}

NGameFile::EResult set_file_size(ulong handle, ulong size) {
  if (IFSFile* file = NFSUtility::get_ref_file(handle)) {
    return file->SetSize(size);
  }
  return NGameFile::kR_OutOfRange;
}

NGameFile::EResult get_file_size(ulong* size, ulong handle) {
  if (IFSFile* file = NFSUtility::get_ref_file(handle)) {
    return file->GetSize(size);
  }
  return NGameFile::kR_OutOfRange;
}

NGameFile::EResult close_file(ulong handle) {
  NFSUtility::del_ref_file(handle);
  return NGameFile::kR_Success;
}

NGameFile::EResult delete_file(const rstl::string& path) {
  return NFSPlatform::delete_file(OS_PATH(path));
}

NGameFile::EResult delete_directory(const rstl::string& path) {
  return NFSPlatform::delete_directory(OS_PATH(path));
}

NGameFile::EResult delete_directory_recursively(const rstl::string& path) {
  return NFSPlatform::delete_directory_recursively(OS_PATH(path));
}

NGameFile::EResult rename_file(const rstl::string& from, const rstl::string& to) {
  const rstl::string osFrom = OS_PATH(from);
  const rstl::string osTo = OS_PATH(to);
  return NFSPlatform::rename_file(osFrom, osTo);
}

NGameFile::EResult rename_directory(const rstl::string& from, const rstl::string& to) {
  const rstl::string osFrom = OS_PATH(from);
  const rstl::string osTo = OS_PATH(to);
  return NFSPlatform::rename_directory(osFrom, osTo);
}

NGameFile::EResult flush_save_data(const rstl::string& path) {
  if (!NFSUtility::should_flush_save(path)) {
    return NGameFile::kR_Success;
  }
  return NFSPlatform::flush_save_data(OS_PATH(path));
}

NGameFile::EResult get_entry_type(NGameFile::EEntryType* type, const rstl::string& path) {
  return NFSPlatform::get_entry_type(type, OS_PATH(path));
}

NGameFile::EResult get_path_exists(bool* exists, const rstl::string& path) {
  return NFSPlatform::get_path_exists(exists, OS_PATH(path));
}

NGameFile::EResult get_modified_time(long* time, const rstl::string& path) {
  if (time == nullptr) {
    return NGameFile::kR_Error;
  }
  if (!NFSUtility::can_check_timestamp(path)) {
    *time = 0;
    return NGameFile::kR_OutOfRange;
  }
  return NFSPlatform::get_modified_time(time, OS_PATH(path));
}

NGameFile::EResult create_entry_recursively(const rstl::string& path, NGameFile::EEntryType type) {
  return NFSPlatform::create_entry_recursively(OS_PATH(path), type);
}

NGameFile::EResult clean(const rstl::string& path) {
  NFSUtility::clean_refs(path);
  return NGameFile::kR_Success;
}

} // namespace NFSImmediate

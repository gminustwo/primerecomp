#pragma once

#include "Kyoto/FileSystem/NGameFile.hpp"

// The system's functions, with the engine's types. Handles are pointers to the system's; paths are
// the system's, too.
namespace NFSPlatform {

NGameFile::EResult open_directory(void* handle, const rstl::string& path, NGameFile::EDirMode mode);
NGameFile::EResult read_directory(ulong* count, NGameFile::SFSDirEntry* entries, void* handle,
                                  const rstl::string& path, NGameFile::EDirMode mode,
                                  ulong maxCount);
NGameFile::EResult get_directory_entry_count(ulong* count, void* handle, const rstl::string& path,
                                             NGameFile::EDirMode mode);
NGameFile::EResult close_directory(void* handle);
NGameFile::EResult open_file(void* handle, const rstl::string& path, NGameFile::EFileMode mode);
NGameFile::EResult read_file(ulong* readLen, void* handle, ulong offset, void* dest, ulong len);
NGameFile::EResult write_file(void* handle, ulong offset, const void* src, ulong len);
NGameFile::EResult flush_file(void* handle);
NGameFile::EResult set_file_size(void* handle, ulong size);
NGameFile::EResult get_file_size(ulong* size, void* handle);
NGameFile::EResult close_file(void* handle);
NGameFile::EResult delete_file(const rstl::string& path);
NGameFile::EResult delete_directory(const rstl::string& path);
NGameFile::EResult delete_directory_recursively(const rstl::string& path);
NGameFile::EResult rename_file(const rstl::string& from, const rstl::string& to);
NGameFile::EResult rename_directory(const rstl::string& from, const rstl::string& to);
NGameFile::EResult flush_save_data(const rstl::string& path);
NGameFile::EResult get_entry_type(NGameFile::EEntryType* type, const rstl::string& path);
NGameFile::EResult get_path_exists(bool* exists, const rstl::string& path);
NGameFile::EResult get_modified_time(long* time, const rstl::string& path);
NGameFile::EResult create_entry_recursively(const rstl::string& path, NGameFile::EEntryType type);

} // namespace NFSPlatform

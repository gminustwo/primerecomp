#pragma once

#include "Kyoto/FileSystem/NGameFile.hpp"

// What the commands do. Handles are the ones of NFSUtility.
namespace NFSImmediate {

NGameFile::EResult open_directory(ulong handle, const rstl::string& path);
NGameFile::EResult read_directory(NGameFile::SFSDirEntry* entry, ulong handle, ulong index,
                                  NGameFile::EDirMode mode);
NGameFile::EResult get_directory_entry_count(ulong* count, ulong handle, NGameFile::EDirMode mode);
NGameFile::EResult close_directory(ulong handle);
NGameFile::EResult open_file(ulong handle, const rstl::string& path);
NGameFile::EResult read_file(ulong* readLen, ulong handle, ulong offset, void* dest, ulong len);
NGameFile::EResult write_file(ulong handle, ulong offset, const void* src, ulong len);
NGameFile::EResult flush_file(ulong handle);
NGameFile::EResult set_file_size(ulong handle, ulong size);
NGameFile::EResult get_file_size(ulong* size, ulong handle);
NGameFile::EResult close_file(ulong handle);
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
NGameFile::EResult clean(const rstl::string& path);

} // namespace NFSImmediate

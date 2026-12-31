#pragma once

#include "Kyoto/FileSystem/CFSId.hpp"
#include "Kyoto/FileSystem/NGameFile.hpp"
#include "rstl/TSignal.hpp"

class COsContext;

// Files by handle: what waits for its result, and what goes on in a device's thread. The callback
// of an _async function (may be null) is called from that thread.
namespace NFileSystem {

void init(COsContext& context);
bool is_init();
void update();
void print();
void shutdown();
void suspend_and_unmount();
void mount_and_resume(COsContext& context);

bool is_host_mounted();
bool is_sd_mounted();
rstl::string build_os_path(const rstl::string& path);
rstl::string build_host_path(const rstl::string& path);
rstl::string build_root_path();
int get_read_alignment_for_file(const rstl::string& path);
int get_write_alignment_for_file(const rstl::string& path);

NGameFile::EResult open_directory(ulong& handle, const rstl::string& path);
bool is_directory_open(const ulong& handle);
NGameFile::EResult open_file(ulong& handle, const rstl::string& path);
bool is_file_open(const ulong& handle);
NGameFile::EResult clean(const rstl::string& path);

NGameFile::EResult read_directory(NGameFile::SFSDirEntry* entry, const ulong& handle, ulong index,
                                  NGameFile::EDirMode mode, ulong priority);
NGameFile::EResult get_directory_entry_count(ulong* count, const ulong& handle,
                                             NGameFile::EDirMode mode, ulong priority);
NGameFile::EResult close_directory(const ulong& handle, ulong priority);
NGameFile::EResult read_file(ulong* readLen, const ulong& handle, ulong offset, void* dest,
                             ulong len, ulong priority);
NGameFile::EResult write_file(const ulong& handle, ulong offset, const void* src, ulong len,
                              ulong priority);
NGameFile::EResult flush_file(const ulong& handle, ulong priority);
NGameFile::EResult set_file_size(const ulong& handle, ulong size, ulong priority);
NGameFile::EResult get_file_size(ulong* size, const ulong& handle, ulong priority);
NGameFile::EResult close_file(const ulong& handle, ulong priority);
NGameFile::EResult delete_file(const rstl::string& path, ulong priority);
NGameFile::EResult delete_directory(const rstl::string& path, ulong priority);
NGameFile::EResult delete_directory_recursively(const rstl::string& path, ulong priority);
NGameFile::EResult rename_file(const rstl::string& from, const rstl::string& to, ulong priority);
NGameFile::EResult rename_directory(const rstl::string& from, const rstl::string& to,
                                    ulong priority);
NGameFile::EResult flush_save_data(const rstl::string& path, ulong priority);
NGameFile::EResult get_entry_type(NGameFile::EEntryType* type, const rstl::string& path,
                                  ulong priority);
NGameFile::EResult get_path_exists(bool* exists, const rstl::string& path, ulong priority);
NGameFile::EResult get_modified_time(long* time, const rstl::string& path, ulong priority);
NGameFile::EResult create_entry_recursively(const rstl::string& path, NGameFile::EEntryType type,
                                            ulong priority);

CFSId read_directory_async(NGameFile::SFSDirEntry* entry, const ulong& handle, ulong index,
                           NGameFile::EDirMode mode, ulong priority,
                           const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                           void* context);
CFSId get_directory_entry_count_async(ulong* count, const ulong& handle, NGameFile::EDirMode mode,
                                      ulong priority,
                                      const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                                      void* context);
CFSId close_directory_async(const ulong& handle, ulong priority,
                            const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                            void* context);
CFSId read_file_async(ulong* readLen, const ulong& handle, ulong offset, void* dest, ulong len,
                      ulong priority,
                      const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                      void* context);
CFSId write_file_async(const ulong& handle, ulong offset, const void* src, ulong len,
                       ulong priority,
                       const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                       void* context);
CFSId flush_file_async(const ulong& handle, ulong priority,
                       const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                       void* context);
CFSId set_file_size_async(const ulong& handle, ulong size, ulong priority,
                          const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                          void* context);
CFSId get_file_size_async(ulong* size, const ulong& handle, ulong priority,
                          const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                          void* context);
CFSId close_file_async(const ulong& handle, ulong priority,
                       const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                       void* context);
CFSId delete_file_async(const rstl::string& path, ulong priority,
                        const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                        void* context);
CFSId delete_directory_async(const rstl::string& path, ulong priority,
                             const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                             void* context);
CFSId delete_directory_recursively_async(const rstl::string& path, ulong priority,
                                         const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                                         void* context);
CFSId rename_file_async(const rstl::string& from, const rstl::string& to, ulong priority,
                        const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                        void* context);
CFSId rename_directory_async(const rstl::string& from, const rstl::string& to, ulong priority,
                             const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                             void* context);
CFSId flush_save_data_async(const rstl::string& path, ulong priority,
                            const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                            void* context);
CFSId get_entry_type_async(NGameFile::EEntryType* type, const rstl::string& path, ulong priority,
                           const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                           void* context);

bool cancel(const CFSId& id);
bool wait(const CFSId& id);
bool is_complete(const CFSId& id);

} // namespace NFileSystem

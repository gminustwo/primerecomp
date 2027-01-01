#pragma once

#include "rstl/string.hpp"
#include "types.h"

class CFSBuffer;
class COsContext;
class IFSDevice;
class IFSDirectory;
class IFSFile;

// What is mounted, the two devices, and what is open. A handle has the letters of its file system
// (DATA, SAVE, DEBUG... as far as they fit) above the hash of the path.
namespace NFSUtility {

void init(COsContext& context);
void shutdown();
void mount(COsContext& context);
void unmount();
void create_devices(COsContext& context);
void iterate_devices(bool (*visit)(IFSDevice&, void*), void* context);
void destroy_devices();
void set_override_root(rstl::string* root);

ulong build_handle(const rstl::string& path);
IFSDevice& device(const rstl::string& path);
IFSDevice& device(const ulong& handle);
ulong get_read_chunk(const ulong& handle);
ulong get_write_chunk(const ulong& handle);
int get_read_alignment_for_file(const rstl::string& path);
int get_write_alignment_for_file(const rstl::string& path);
bool is_rom_mounted();
bool is_host_mounted();
bool is_sd_mounted();
bool is_valid_read_size(const ulong& handle, ulong len);
bool is_valid_write_size(const ulong& handle, ulong len);
bool should_flush_save(const rstl::string& path);
bool can_check_timestamp(const rstl::string& path);

// These return buf.
ulong get_max_path_length();
char* build_os_path(char* buf, const rstl::string& path, ulong size);
char* build_host_path(char* buf, const rstl::string& path, ulong size);
char* build_root_path(char* buf, ulong size);

bool add_ref_directory(const ulong& handle, const rstl::string& path);
void del_ref_directory(const ulong& handle);
IFSDirectory* get_ref_directory(const ulong& handle);
const char* get_directory_path(const ulong& handle); // null when it isn't open
bool add_ref_file(const ulong& handle, const rstl::string& path);
void del_ref_file(const ulong& handle);
IFSFile* get_ref_file(const ulong& handle);
const char* get_file_path(const ulong& handle); // the same
void clean_refs(const rstl::string& path);

CFSBuffer* acquire_read_buffer(const ulong& handle, ulong offset, ulong len);
void release_read_buffer(CFSBuffer* buffer);

} // namespace NFSUtility

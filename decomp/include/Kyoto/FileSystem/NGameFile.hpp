#pragma once

#include "Kyoto/IFileBase.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CFileSystemCache;
class CFileSystemRequest;
class CGameFile;
class COsContext;
template < typename R, typename... Args >
class TFunctorR;

namespace NGameFile {

// What the system's results become; the names are ours.
enum EResult {
  kR_Success = 0,
  kR_OutOfRange = 1, // also for what isn't open
  kR_Invalid = 3,    // damaged data, a path that is too long, a size that doesn't work
  kR_AlreadyExists = 4,
  kR_NoSpace = 5,
  kR_NoMemory = 6,
  kR_NotFound = 8,
  kR_NotEmpty = 9,
  kR_Locked = 10,
  kR_Changed = 11,
  kR_Error = 12, // everything else
  kR_Canceled = 14,
  kR_NotImplemented = 15,
  kR_EndOfFile = 16,
  kR_Unknown17 = 17,
};

// The same as the priorities of the requests.
enum EPriority { kP_Zero, kP_One, kP_Two };
enum EFileMode {
  kFM_Read,
  kFM_Write, // empties the file
  kFM_ReadWrite,
};
enum EDirMode { kDM_Directories, kDM_Files, kDM_All };
enum EEntryType { kET_Directory, kET_File };

struct SFSDir {
  SFSDir();

  ulong mHandle; // all ones when it isn't open
  rstl::string mPath;
  ulong mCount; // how many entries
};
CHECK_SIZEOF(SFSDir, 0x28);

struct SFSDirEntry {
  bool mIsDirectory;
  rstl::string mName;
};
CHECK_SIZEOF(SFSDirEntry, 0x20);

void init(COsContext& context);
void update();
void clean();
void print();
void shutdown();
void set_file_system_cache(CFileSystemCache* cache);
CFileSystemCache* get_file_system_cache();

bool file_exists(const rstl::string& path);
bool file_is_newer_than(const rstl::string& path, const rstl::string& other);
long file_modified_time(const rstl::string& path); // 0 when there is none
bool is_safe_to_write(const rstl::string& path);
bool file_delete(const rstl::string& path);
bool file_delete_directory(const rstl::string& path);
bool file_delete_directory_recursive(const rstl::string& path);

size_t sync_read(CGameFile& file, void* dest, ulong len);
size_t sync_seek_read(CGameFile& file, void* dest, ulong len, IFileBase::ESeekOrigin origin,
                      long offset);
rstl::ncrc_ptr< CFileSystemRequest > async_read(CGameFile& file, void* dest, ulong len);
rstl::ncrc_ptr< CFileSystemRequest > async_seek_read(CGameFile& file, void* dest, ulong len,
                                                     IFileBase::ESeekOrigin origin, long offset);
rstl::ncrc_ptr< CFileSystemRequest > async_seek_read_prio(CGameFile& file, void* dest, ulong len,
                                                          IFileBase::ESeekOrigin origin,
                                                          long offset, EPriority priority);
rstl::ncrc_ptr< CFileSystemRequest > async_read_prio(CGameFile& file, void* dest, ulong len,
                                                     EPriority priority);
rstl::ncrc_ptr< CFileSystemRequest >
async_read_prio(CGameFile& file, void* dest, ulong len, EPriority priority,
                const TFunctorR< void, void* >* callback, void* context);
void sync_write(CGameFile& file, const void* src, ulong len);
void sync_seek_write(CGameFile& file, const void* src, ulong len, IFileBase::ESeekOrigin origin,
                     long offset);
// Waits until it is over, and lets go of it.
void cancel_read_request(rstl::ncrc_ptr< CFileSystemRequest >& request);
// The callback comes while nothing is mounted.
void remount(COsContext& context, const TFunctorR< void, void* >* callback, void* callbackContext);
bool is_host_mounted();
bool is_sd_mounted();
// False for an empty file.
bool sync_read_file(const rstl::string& path, rstl::single_ptr< uchar >& out, ulong& len);
bool sync_write_file(const rstl::string& path, const void* src, ulong len);
void post_init_unit_tests();

} // namespace NGameFile

#include "Kyoto/FileSystem/NGameFile.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/FileSystem/CGameFile.hpp"
#include "Kyoto/FileSystem/NFileSystem.hpp"

namespace NGameFile {

extern int sRefCount;
extern CFileSystemCache* spFileSystemCache;

int sRefCount = 0;
CFileSystemCache* spFileSystemCache = nullptr;

SFSDir::SFSDir() : mHandle(~0ul), mCount(0) {}

void init(COsContext& context) {
  if (__atomic_fetch_add(&sRefCount, 1, __ATOMIC_ACQ_REL) == 0) {
    NFileSystem::init(context);
  }
}

void update() { NFileSystem::update(); }

void clean() { NFileSystem::clean(rstl::string_l("data")); }

void print() { NFileSystem::print(); }

void shutdown() {
  if (__atomic_sub_fetch(&sRefCount, 1, __ATOMIC_ACQ_REL) == 0) {
    NFileSystem::shutdown();
  }
}

void set_file_system_cache(CFileSystemCache* cache) { spFileSystemCache = cache; }

CFileSystemCache* get_file_system_cache() { return spFileSystemCache; }

bool file_exists(const rstl::string& path) {
  bool exists = false;
  return NFileSystem::get_path_exists(&exists, path, 1) == kR_Success && exists;
}

bool file_is_newer_than(const rstl::string& path, const rstl::string& other) {
  long time = 0;
  if (NFileSystem::get_modified_time(&time, path, 1) != kR_Success) {
    time = 0;
  }
  long otherTime = 0;
  if (NFileSystem::get_modified_time(&otherTime, other, 1) != kR_Success) {
    otherTime = 0;
  }
  return time > otherTime;
}

long file_modified_time(const rstl::string& path) {
  long time = 0;
  return NFileSystem::get_modified_time(&time, path, 1) == kR_Success ? time : 0;
}

bool is_safe_to_write(const rstl::string&) { return true; }

bool file_delete(const rstl::string& path) {
  return NFileSystem::delete_file(path, 1) == kR_Success;
}

bool file_delete_directory(const rstl::string& path) {
  return NFileSystem::delete_directory(path, 1) == kR_Success;
}

bool file_delete_directory_recursive(const rstl::string& path) {
  return NFileSystem::delete_directory_recursively(path, 1) == kR_Success;
}

size_t sync_read(CGameFile& file, void* dest, ulong len) {
  return file.SeekRead(dest, len, IFileBase::kSO_Cur, 0);
}

size_t sync_seek_read(CGameFile& file, void* dest, ulong len, IFileBase::ESeekOrigin origin,
                      long offset) {
  return file.SeekRead(dest, len, origin, offset);
}

rstl::ncrc_ptr< CFileSystemRequest > async_read(CGameFile& file, void* dest, ulong len) {
  return file.AsyncSeekReadPrio(dest, len, IFileBase::kSO_Cur, 0, kP_One, nullptr, nullptr);
}

rstl::ncrc_ptr< CFileSystemRequest > async_seek_read(CGameFile& file, void* dest, ulong len,
                                                     IFileBase::ESeekOrigin origin, long offset) {
  return file.AsyncSeekReadPrio(dest, len, origin, offset, kP_One, nullptr, nullptr);
}

rstl::ncrc_ptr< CFileSystemRequest > async_seek_read_prio(CGameFile& file, void* dest, ulong len,
                                                          IFileBase::ESeekOrigin origin,
                                                          long offset, EPriority priority) {
  return file.AsyncSeekReadPrio(dest, len, origin, offset, priority, nullptr, nullptr);
}

rstl::ncrc_ptr< CFileSystemRequest > async_read_prio(CGameFile& file, void* dest, ulong len,
                                                     EPriority priority) {
  return file.AsyncSeekReadPrio(dest, len, IFileBase::kSO_Cur, 0, priority, nullptr, nullptr);
}

rstl::ncrc_ptr< CFileSystemRequest >
async_read_prio(CGameFile& file, void* dest, ulong len, EPriority priority,
                const TFunctorR< void, void* >* callback, void* context) {
  return file.AsyncSeekReadPrio(dest, len, IFileBase::kSO_Cur, 0, priority, callback, context);
}

void sync_write(CGameFile& file, const void* src, ulong len) {
  file.SeekWrite(src, len, IFileBase::kSO_Cur, 0);
}

void sync_seek_write(CGameFile& file, const void* src, ulong len, IFileBase::ESeekOrigin origin,
                     long offset) {
  file.SeekWrite(src, len, origin, offset);
}

void cancel_read_request(rstl::ncrc_ptr< CFileSystemRequest >& request) {
  if (request) {
    request->PostCancelRequest();
    request->WaitUntilComplete();
  }
  request = rstl::ncrc_ptr< CFileSystemRequest >();
}

void remount(COsContext& context, const TFunctorR< void, void* >* callback,
             void* callbackContext) {
  NFileSystem::suspend_and_unmount();
  if (callback != nullptr) {
    (*callback)(callbackContext);
  }
  NFileSystem::mount_and_resume(context);
}

bool is_host_mounted() { return NFileSystem::is_host_mounted(); }

bool is_sd_mounted() { return NFileSystem::is_sd_mounted(); }

bool sync_read_file(const rstl::string& path, rstl::single_ptr< uchar >& out, ulong& len) {
  CGameFile file(path);
  const size_t size = file.CGameFile::GetFileSize();
  if (size == 0) {
    return false;
  }
  const int alignment = file.CGameFile::GetReadAlignment();
  uchar* data = static_cast< uchar* >(CMemory::Alloc(
      size, IAllocator::kHI_Aligned, IAllocator::kSC_Default, alignment, "NA", "uint8"));
  file.CGameFile::Read(data, size);
  out.reset(data);
  len = size;
  return true;
}

bool sync_write_file(const rstl::string& path, const void* src, ulong len) {
  CGameFile file(path);
  file.CGameFile::Write(src, len);
  return true;
}

void post_init_unit_tests() {}

} // namespace NGameFile

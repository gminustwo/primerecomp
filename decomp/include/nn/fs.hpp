#pragma once

#include "nn/account.hpp"
#include "nn/os.hpp"
#include "types.h"

// The console's files, as far as the engine uses them.
namespace nn {

namespace fs {

enum { kResultPathAlreadyExists = 2 };

enum DirectoryEntryType { DirectoryEntryType_Directory, DirectoryEntryType_File };
enum { OpenDirectoryMode_Directory = 1, OpenDirectoryMode_File = 2 };
enum { OpenMode_Read = 1, OpenMode_Write = 2, OpenMode_AllowAppend = 4 };

struct DirectoryEntry {
  char name[0x301];
  char x301_[3];
  char type;
  char x305_[3];
  long size;
};
CHECK_SIZEOF(DirectoryEntry, 0x310);

struct DirectoryHandle { void* handle; };
struct FileHandle { void* handle; };
struct ReadOption { uint value; };
struct WriteOption { uint flags; };

void SetAllocator(void* (*allocate)(size_t), void (*free)(void*, size_t));

Result OpenDirectory(DirectoryHandle* handle, const char* path, int mode);
Result ReadDirectory(long* count, DirectoryEntry* entries, DirectoryHandle handle, long maxCount);
Result GetDirectoryEntryCount(long* count, DirectoryHandle handle);
void CloseDirectory(DirectoryHandle handle);

Result OpenFile(FileHandle* handle, const char* path, int mode);
Result ReadFile(size_t* readLen, FileHandle handle, long offset, void* dest, size_t len,
                const ReadOption& option);
Result WriteFile(FileHandle handle, long offset, const void* src, size_t len,
                 const WriteOption& option);
Result FlushFile(FileHandle handle);
Result SetFileSize(FileHandle handle, long size);
Result GetFileSize(long* size, FileHandle handle);
void CloseFile(FileHandle handle);

Result CreateFile(const char* path, long size);
Result CreateDirectory(const char* path);
Result DeleteFile(const char* path);
Result DeleteDirectory(const char* path);
Result DeleteDirectoryRecursively(const char* path);
Result RenameFile(const char* from, const char* to);
Result RenameDirectory(const char* from, const char* to);
Result GetEntryType(DirectoryEntryType* type, const char* path);

Result QueryMountRomCacheSize(size_t* size);
Result MountRom(const char* name, void* cache, size_t cacheSize);
Result EnsureSaveData(const account::Uid& user);
Result MountSaveData(const char* name, const account::Uid& user);
Result GetSaveDataSize(long* size, long* journalSize, const account::Uid& user);
Result Commit(const char* name);
void Unmount(const char* name);

} // namespace fs
} // namespace nn

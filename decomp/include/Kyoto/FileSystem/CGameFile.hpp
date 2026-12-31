#pragma once

#include "Kyoto/Basics/CFilePath.hpp"
#include "Kyoto/FileSystem/NGameFile.hpp"
#include "Kyoto/IFileBase.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/string.hpp"

template < typename R, typename... Args >
class TFunctorR;

// A file on one of the devices. The Async functions only start something; their callbacks (may be
// null) are called from the device's thread.
class CGameFile : public IFileBase {
public:
  explicit CGameFile(const rstl::string& path);
  ~CGameFile() override;
  bool IsOpen() const override;
  bool Close() override;
  rstl::string GetFileName() const override;
  size_t GetFileSize() const override;
  size_t GetFilePosition() const override;
  int GetReadAlignment() const override;
  int GetWriteAlignment() const override;
  size_t Read(void* dest, size_t len) override;
  size_t Write(const void* src, size_t len) override;
  rstl::ncrc_ptr< CFileSystemRequest > AsyncRead(void* dest, size_t len, ESeekOrigin origin,
                                                 long offset, EPriority priority) override;
  bool Seek(ESeekOrigin origin, long offset) override;
  size_t SeekRead(void* dest, size_t len, ESeekOrigin origin, long offset) override;
  void SeekWrite(const void* src, size_t len, ESeekOrigin origin, long offset) override;
  bool FlushToDisk() override;

  void ReacquireFileHandle();
  void ReleaseFileHandle();
  // From the end isn't supported: that is the start as well.
  long CalcFileOffset(ESeekOrigin origin, long offset) const;
  void UpdateFilePosition(size_t position);
  rstl::ncrc_ptr< CFileSystemRequest >
  AsyncSeekReadPrio(void* dest, size_t len, ESeekOrigin origin, long offset,
                    NGameFile::EPriority priority, const TFunctorR< void, void* >* callback,
                    void* context);
  rstl::ncrc_ptr< CFileSystemRequest >
  AsyncSaveSeekReadPrio(void* dest, size_t len, ESeekOrigin origin, long offset,
                        NGameFile::EPriority priority, const TFunctorR< void, void* >* callback,
                        void* context);
  rstl::ncrc_ptr< CFileSystemRequest > AsyncSeekWrite(const void* src, size_t len,
                                                      ESeekOrigin origin, long offset);
  rstl::ncrc_ptr< CFileSystemRequest > AsyncSaveSeekWrite(const void* src, size_t len,
                                                          ESeekOrigin origin, long offset);

  static size_t GetReadAlignmentForFile_NFS(const rstl::string& path);
  static size_t GetWriteAlignmentForFile_NFS(const rstl::string& path);
  static int GetSaveStatus();
  static rstl::string GetOsPath(const rstl::string& path);
  static rstl::string GetHostPath(const rstl::string& path);
  static CFilePath GetCurrentWorkingDirectory_NFS();
  // At once, without the devices' threads.
  static void WriteOnException_NFS(const rstl::string& path, const void* src, size_t len);
  static rstl::ncrc_ptr< CFileSystemRequest > AsyncDeleteFile_NFS(const rstl::string& path);
  static rstl::ncrc_ptr< CFileSystemRequest > AsyncFlushSaveData_NFS(const rstl::string& path);
  static bool FileExistsInCache_NFS(const rstl::string& path);
  static bool OpenDir(const rstl::string& path, NGameFile::SFSDir& dir);
  static bool ReadDir(NGameFile::SFSDir& dir, NGameFile::SFSDirEntry& entry, ulong index);
  static bool CloseDir(NGameFile::SFSDir& dir);
  // Null when it can't be opened; the number of entries is there when the request is complete.
  static rstl::ncrc_ptr< CFileSystemRequest > OpenDirAsync(const rstl::string& path,
                                                           NGameFile::SFSDir& dir);
  static rstl::ncrc_ptr< CFileSystemRequest >
  ReadDirAsync(NGameFile::SFSDir& dir, NGameFile::SFSDirEntry& entry, ulong index);
  static rstl::ncrc_ptr< CFileSystemRequest > CloseDirAsync(NGameFile::SFSDir& dir);

private:
  size_t mPosition;
  rstl::string mPath;
  ulong mHandle;
};
CHECK_SIZEOF(CGameFile, 0x30);

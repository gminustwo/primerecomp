#pragma once

#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/FileSystem/NGameFile.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"

// The names of all the files below a directory, listed once a little at a time.
class CFileSystemCache {
public:
  // How many directories and files to make room for.
  CFileSystemCache(const rstl::string& root, uint directories, uint files);

  // Goes on until something has to be waited for.
  void Update();
  bool IsComplete();
  bool GetFileExists(const rstl::string& path) const;
  inline const rstl::vector< rstl::string >& GetDirectories() const { return mDirectories; }
  inline const rstl::vector< rstl::string >& GetFiles() const { return mFiles; }

private:
  enum EState { kS_Start, kS_Open, kS_Read, kS_Close, kS_Complete };

  EState mState;
  rstl::ncrc_ptr< CFileSystemRequest > mOpenRequest;
  rstl::ncrc_ptr< CFileSystemRequest > mReadRequest;
  rstl::ncrc_ptr< CFileSystemRequest > mCloseRequest;
  rstl::vector< rstl::string > mPending; // directories that weren't listed yet
  rstl::vector< rstl::string > mDirectories;
  rstl::vector< rstl::string > mFiles; // sorted when complete
  rstl::string mRoot;
  NGameFile::SFSDir mDir;
  NGameFile::SFSDirEntry mEntry;
  ulong mIndex;

  struct SLayout;
};
CHECK_SIZEOF(CFileSystemCache, 0xd0);

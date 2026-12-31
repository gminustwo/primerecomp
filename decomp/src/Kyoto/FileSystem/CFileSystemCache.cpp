#include "Kyoto/FileSystem/CFileSystemCache.hpp"

#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/FileSystem/CGameFile.hpp"
#include "rstl/algorithm.hpp"

typedef rstl::vector< rstl::string >::iterator CPathIterator;

template void rstl::sort(CPathIterator, CPathIterator);
template void rstl::__sort3(rstl::string&, rstl::string&, rstl::string&);

namespace {

// Paths are listed as "./..." but asked for without it.
inline void RemoveDot(rstl::vector< rstl::string >& paths) {
  for (CPathIterator it = paths.begin(); it != paths.end(); ++it) {
    if (CStringExtras::BeginsWith(*it, rstl::string_l("./"))) {
      *it = it->substr(2, rstl::string::npos);
    }
  }
}

// Makes room by doubling before push_back does.
inline void AddPath(rstl::vector< rstl::string >& paths, const rstl::string& path) {
  const ulong needed = paths.size() + 1;
  if (needed > ulong(paths.capacity())) {
    ulong capacity = paths.capacity() == 0 ? 1 : paths.capacity() * 2;
    while (capacity < needed) {
      capacity *= 2;
    }
    paths.reserve(capacity);
  }
  paths.push_back(path);
}

} // namespace

CFileSystemCache::CFileSystemCache(const rstl::string& root, uint directories, uint files)
: mState(kS_Start), mRoot(root), mEntry(), mIndex(0) {
  mPending.reserve(directories);
  mDirectories.reserve(directories);
  mFiles.reserve(files);
}

void CFileSystemCache::Update() {
  while (true) {
    switch (mState) {
    case kS_Start:
      mDirectories.clear();
      mFiles.clear();
      mPending.clear();
      mPending.push_back(mRoot);
      mState = kS_Open;
      break;

    case kS_Open:
      if (!mOpenRequest) {
        const rstl::string path(mPending.back());
        mPending.pop_back();
        mIndex = 0;
        mOpenRequest = CGameFile::OpenDirAsync(path, mDir);
      }
      if (!mOpenRequest->IsComplete()) {
        return;
      }
      mState = mIndex < mDir.mCount ? kS_Read : kS_Close;
      break;

    case kS_Read: {
      if (!mReadRequest) {
        mReadRequest = CGameFile::ReadDirAsync(mDir, mEntry, mIndex);
      }
      if (!mReadRequest->IsComplete()) {
        return;
      }
      const char last = mDir.mPath[mDir.mPath.length() - 1];
      const rstl::string path(last == ':' || last == '/' ? mDir.mPath + mEntry.mName
                                                         : mDir.mPath + "/" + mEntry.mName);
      if (mEntry.mIsDirectory) {
        AddPath(mPending, path);
        AddPath(mDirectories, path);
      } else {
        AddPath(mFiles, path);
      }
      if (++mIndex >= mDir.mCount) {
        mState = kS_Close;
      }
      mReadRequest.reset();
      break;
    }

    case kS_Close:
      if (!mCloseRequest) {
        mCloseRequest = CGameFile::CloseDirAsync(mDir);
        mOpenRequest.reset();
      }
      if (!mCloseRequest->IsComplete()) {
        return;
      }
      mCloseRequest.reset();
      if (!mPending.empty()) {
        mState = kS_Open;
        break;
      }
      mState = kS_Complete;
      mOpenRequest.reset();
      mReadRequest.reset();
      mCloseRequest.reset();
      RemoveDot(mDirectories);
      RemoveDot(mFiles);
      rstl::sort(mFiles.begin(), mFiles.end());
      return;

    case kS_Complete:
      return;
    }
  }
}

bool CFileSystemCache::IsComplete() { return mState == kS_Complete; }

bool CFileSystemCache::GetFileExists(const rstl::string& path) const {
  return rstl::binary_find(mFiles.begin(), mFiles.end(), path, rstl::less< rstl::string >()) !=
         mFiles.end();
}

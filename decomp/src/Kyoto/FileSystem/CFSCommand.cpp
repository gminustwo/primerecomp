#include "Kyoto/FileSystem/CFSCommand.hpp"

#include "Kyoto/FileSystem/NFSImmediate.hpp"

bool CFSCommand::Execute() {
  NGameFile::EResult result;
  const bool done = (*this)(result);
  if (done) {
    mCallback(result, mContext);
  }
  return done;
}

void CFSCommand::Cancel() {
  const NGameFile::EResult result = NGameFile::kR_Canceled;
  mCallback(result, mContext);
}

void CFSCommand::Print() const {}

bool CFSCommand::Compare(const CFSId& id) const { return id == mId; }

ulong CFSCommand::Prioritize() { return mPriority; }

bool CFSCommandNoop::operator()(NGameFile::EResult& result) {
  result = NGameFile::kR_Success;
  return true;
}

void CFSCommandNoop::Print() const {}

bool CFSCommandOpenDirectory::operator()(NGameFile::EResult& result) {
  result = NFSImmediate::open_directory(mHandle, mPath);
  return true;
}

void CFSCommandOpenDirectory::Print() const {}

bool CFSCommandReadDirectory::operator()(NGameFile::EResult& result) {
  result = NFSImmediate::read_directory(mEntry, mHandle, mIndex, mMode);
  return true;
}

void CFSCommandReadDirectory::Print() const {}

bool CFSCommandGetDirectoryEntryCount::operator()(NGameFile::EResult& result) {
  result = NFSImmediate::get_directory_entry_count(mCount, mHandle, mMode);
  return true;
}

void CFSCommandGetDirectoryEntryCount::Print() const {}

bool CFSCommandCloseDirectory::operator()(NGameFile::EResult& result) {
  result = NFSImmediate::close_directory(mHandle);
  return true;
}

void CFSCommandCloseDirectory::Print() const {}

bool CFSCommandOpenFile::operator()(NGameFile::EResult& result) {
  result = NFSImmediate::open_file(mHandle, mPath);
  return true;
}

void CFSCommandOpenFile::Print() const {}

bool CFSCommandReadFile::operator()(NGameFile::EResult& result) {
  ulong readLen = 0;
  result = NFSImmediate::read_file(&readLen, mHandle, mOffset + mDone,
                                   static_cast< uchar* >(mDest) + mDone, mLen - mDone);
  if (result == NGameFile::kR_EndOfFile) {
    mDone += readLen;
    if (mReadLen != nullptr) {
      *mReadLen = mDone;
    }
    return true;
  }
  if (result != NGameFile::kR_Success) {
    return true;
  }
  mDone += readLen;
  if (mReadLen != nullptr) {
    *mReadLen = mDone;
  }
  return mDone >= mLen;
}

void CFSCommandReadFile::Print() const {}

bool CFSCommandWriteFile::operator()(NGameFile::EResult& result) {
  result = NFSImmediate::write_file(mHandle, mOffset, mSrc, mLen);
  if (result == NGameFile::kR_Success) {
    result = NFSImmediate::flush_file(mHandle);
  }
  return true;
}

void CFSCommandWriteFile::Print() const {}

bool CFSCommandFlushFile::operator()(NGameFile::EResult& result) {
  result = NFSImmediate::flush_file(mHandle);
  return true;
}

void CFSCommandFlushFile::Print() const {}

bool CFSCommandSetFileSize::operator()(NGameFile::EResult& result) {
  result = NFSImmediate::set_file_size(mHandle, mSize);
  return true;
}

void CFSCommandSetFileSize::Print() const {}

bool CFSCommandGetFileSize::operator()(NGameFile::EResult& result) {
  result = NFSImmediate::get_file_size(mSize, mHandle);
  return true;
}

void CFSCommandGetFileSize::Print() const {}

bool CFSCommandCloseFile::operator()(NGameFile::EResult& result) {
  result = NFSImmediate::close_file(mHandle);
  return true;
}

void CFSCommandCloseFile::Print() const {}

bool CFSCommandDeleteFile::operator()(NGameFile::EResult& result) {
  result = NFSImmediate::delete_file(mPath);
  return true;
}

void CFSCommandDeleteFile::Print() const {}

bool CFSCommandDeleteDirectory::operator()(NGameFile::EResult& result) {
  result = NFSImmediate::delete_directory(mPath);
  return true;
}

void CFSCommandDeleteDirectory::Print() const {}

bool CFSCommandDeleteDirectoryRecursively::operator()(NGameFile::EResult& result) {
  result = NFSImmediate::delete_directory_recursively(mPath);
  return true;
}

void CFSCommandDeleteDirectoryRecursively::Print() const {}

bool CFSCommandRenameFile::operator()(NGameFile::EResult& result) {
  result = NFSImmediate::rename_file(mFrom, mTo);
  return true;
}

void CFSCommandRenameFile::Print() const {}

bool CFSCommandRenameDirectory::operator()(NGameFile::EResult& result) {
  result = NFSImmediate::rename_directory(mFrom, mTo);
  return true;
}

void CFSCommandRenameDirectory::Print() const {}

bool CFSCommandFlushSaveData::operator()(NGameFile::EResult& result) {
  result = NFSImmediate::flush_save_data(mPath);
  return true;
}

void CFSCommandFlushSaveData::Print() const {}

bool CFSCommandGetEntryType::operator()(NGameFile::EResult& result) {
  result = NFSImmediate::get_entry_type(mType, mPath);
  return true;
}

void CFSCommandGetEntryType::Print() const {}

bool CFSCommandGetPathExists::operator()(NGameFile::EResult& result) {
  result = NFSImmediate::get_path_exists(mExists, mPath);
  return true;
}

void CFSCommandGetPathExists::Print() const {}

bool CFSCommandGetModifiedTime::operator()(NGameFile::EResult& result) {
  result = NFSImmediate::get_modified_time(mTime, mPath);
  return true;
}

void CFSCommandGetModifiedTime::Print() const {}

bool CFSCommandCreateEntryRecursively::operator()(NGameFile::EResult& result) {
  result = NFSImmediate::create_entry_recursively(mPath, mType);
  return true;
}

void CFSCommandCreateEntryRecursively::Print() const {}

bool CFSCommandClean::operator()(NGameFile::EResult& result) {
  result = NFSImmediate::clean(mPath);
  return true;
}

void CFSCommandClean::Print() const {}

#include "Kyoto/FileSystem/CGameFile.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "Kyoto/FileSystem/CFileSystemCache.hpp"
#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/FileSystem/NFSImmediate.hpp"
#include "Kyoto/FileSystem/NFSUtility.hpp"
#include "Kyoto/FileSystem/NFileSystem.hpp"

typedef TFunctorR< void, void* > CCompleted;

// Waits for one of the file system's commands. The command calls back into it, so it stays where
// it is until then.
class CCommandRequest : public CFileSystemRequest {
public:
  inline CCommandRequest(const CCompleted* callback, void* context)
  : mId(false)
  , mResult(NGameFile::EResult(-1))
  , mOnComplete(&StaticCallback)
  , mCallback(callback)
  , mContext(context)
  , mComplete(false) {}
  ~CCommandRequest() override {
    CCommandRequest::PostCancelRequest();
    if (!IsComplete()) {
      WaitUntilComplete();
    }
  }
  void WaitUntilComplete() override { NFileSystem::wait(mId); }
  bool IsComplete() const override { return mComplete; }
  bool IsSuccessful() const override { return mComplete && mResult == NGameFile::kR_Success; }
  bool PostCancelRequest() override { return mComplete || NFileSystem::cancel(mId); }
  NGameFile::EResult GetResult() const override { return mResult; }

  inline void SetId(const CFSId& id) { mId = id; }
  inline const TFunctorR< void, const NGameFile::EResult&, void* >* GetOnComplete() const {
    return &mOnComplete;
  }

private:
  static void StaticCallback(const NGameFile::EResult& result, void* context) {
    CCommandRequest* self = static_cast< CCommandRequest* >(context);
    if (self->mCallback != nullptr) {
      (*self->mCallback)(self->mContext);
    }
    self->mResult = result;
    __atomic_thread_fence(__ATOMIC_SEQ_CST);
    self->mComplete = true;
  }

  CFSId mId;
  NGameFile::EResult mResult;
  TFunctorR< void, const NGameFile::EResult&, void* > mOnComplete;
  const CCompleted* mCallback;
  void* mContext;
  bool mComplete;
};
CHECK_SIZEOF(CCommandRequest, 0x50);

template class rstl::rc_ptr_private::rc_ptr_emplace_control_block< CCommandRequest >;
template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<
    CCommandRequest, rstl_pool::TPooledThreadAllocator< IAllocator::kCA_FileSystem > >;

template void TFunctorR< void, const NGameFile::EResult&, void* >::InvokeFreeFunction(const NGameFile::EResult&,
                                                                                    void*) const;

size_t CGameFile::GetReadAlignmentForFile_NFS(const rstl::string& path) {
  return NFileSystem::get_read_alignment_for_file(path);
}

size_t CGameFile::GetWriteAlignmentForFile_NFS(const rstl::string& path) {
  return NFileSystem::get_write_alignment_for_file(path);
}

int CGameFile::GetSaveStatus() { return 0; }

rstl::string CGameFile::GetOsPath(const rstl::string& path) {
  return NFileSystem::build_os_path(path);
}

rstl::string CGameFile::GetHostPath(const rstl::string& path) {
  return NFileSystem::build_host_path(path);
}

CFilePath CGameFile::GetCurrentWorkingDirectory_NFS() {
  return CFilePath(NFileSystem::build_root_path().c_str(), CFilePath::kPF_None);
}

CGameFile::CGameFile(const rstl::string& path) : mPosition(0), mPath(path), mHandle(~0ul) {
  ReacquireFileHandle();
}

void CGameFile::ReacquireFileHandle() {
  if (!NFileSystem::is_file_open(mHandle)) {
    NFileSystem::open_file(mHandle, mPath);
  }
}

CGameFile::~CGameFile() { ReleaseFileHandle(); }

void CGameFile::ReleaseFileHandle() {
  if (NFileSystem::is_file_open(mHandle)) {
    NFileSystem::close_file_async(mHandle, 2, nullptr, nullptr);
  }
}

bool CGameFile::IsOpen() const { return NFileSystem::is_file_open(mHandle); }

bool CGameFile::Close() {
  ReleaseFileHandle();
  return true;
}

size_t CGameFile::Read(void* dest, size_t len) { return SeekRead(dest, len, kSO_Cur, 0); }

size_t CGameFile::SeekRead(void* dest, size_t len, ESeekOrigin origin, long offset) {
  const long position = CalcFileOffset(origin, offset);
  ulong readLen = 0;
  NFileSystem::read_file(&readLen, mHandle, position, dest, len, 1);
  UpdateFilePosition(position + readLen);
  return readLen;
}

long CGameFile::CalcFileOffset(ESeekOrigin origin, long offset) const {
  switch (origin) {
  case kSO_Set:
    return offset;
  case kSO_Cur:
    return mPosition + offset;
  default:
    return 0;
  }
}

void CGameFile::UpdateFilePosition(size_t position) { mPosition = position; }

rstl::ncrc_ptr< CFileSystemRequest > CGameFile::AsyncRead(void* dest, size_t len,
                                                          ESeekOrigin origin, long offset,
                                                          EPriority priority) {
  return AsyncSeekReadPrio(dest, len, origin, offset, NGameFile::EPriority(priority), nullptr,
                           nullptr);
}

rstl::ncrc_ptr< CFileSystemRequest >
CGameFile::AsyncSeekReadPrio(void* dest, size_t len, ESeekOrigin origin, long offset,
                             NGameFile::EPriority priority, const CCompleted* callback,
                             void* context) {
  const long position = CalcFileOffset(origin, offset);
  CMemory::COverrideAllocationHintPusher hint(IAllocator::kHI_Object);
  rstl::ncrc_ptr< CCommandRequest > request = rstl::allocate_ncrc_ptr< CCommandRequest >(
      rstl_pool::TPooledThreadAllocator< IAllocator::kCA_FileSystem >(), callback, context);
  request->SetId(NFileSystem::read_file_async(nullptr, mHandle, position, dest, len, priority,
                                              request->GetOnComplete(), request.get()));
  UpdateFilePosition(position + len);
  return rstl::ncrc_ptr< CFileSystemRequest >(request);
}

rstl::ncrc_ptr< CFileSystemRequest >
CGameFile::AsyncSaveSeekReadPrio(void* dest, size_t len, ESeekOrigin origin, long offset,
                                 NGameFile::EPriority priority, const CCompleted* callback,
                                 void* context) {
  return AsyncSeekReadPrio(dest, len, origin, offset, priority, callback, context);
}

bool CGameFile::Seek(ESeekOrigin origin, long offset) {
  UpdateFilePosition(CalcFileOffset(origin, offset));
  return true;
}

size_t CGameFile::Write(const void* src, size_t len) {
  SeekWrite(src, len, kSO_Cur, 0);
  return len;
}

void CGameFile::SeekWrite(const void* src, size_t len, ESeekOrigin origin, long offset) {
  const long position = CalcFileOffset(origin, offset);
  NFileSystem::write_file(mHandle, position, src, len, 1);
  UpdateFilePosition(position + len);
}

bool CGameFile::FlushToDisk() { return false; }

void CGameFile::WriteOnException_NFS(const rstl::string& path, const void* src, size_t len) {
  const ulong handle = NFSUtility::build_handle(path);
  if (NFSImmediate::open_file(handle, path) == NGameFile::kR_Success) {
    NFSImmediate::write_file(handle, 0, src, len);
    NFSImmediate::close_file(handle);
  }
}

rstl::ncrc_ptr< CFileSystemRequest > CGameFile::AsyncSeekWrite(const void* src, size_t len,
                                                               ESeekOrigin origin, long offset) {
  const long position = CalcFileOffset(origin, offset);
  CMemory::COverrideAllocationHintPusher hint(IAllocator::kHI_Object);
  rstl::ncrc_ptr< CCommandRequest > request =
      rstl::make_ncrc_ptr< CCommandRequest >(nullptr, nullptr);
  request->SetId(NFileSystem::write_file_async(mHandle, position, src, len, 1,
                                               request->GetOnComplete(), request.get()));
  UpdateFilePosition(position + len);
  return rstl::ncrc_ptr< CFileSystemRequest >(request);
}

rstl::ncrc_ptr< CFileSystemRequest >
CGameFile::AsyncSaveSeekWrite(const void* src, size_t len, ESeekOrigin origin, long offset) {
  return AsyncSeekWrite(src, len, origin, offset);
}

rstl::ncrc_ptr< CFileSystemRequest > CGameFile::AsyncDeleteFile_NFS(const rstl::string& path) {
  CMemory::COverrideAllocationHintPusher hint(IAllocator::kHI_Object);
  rstl::ncrc_ptr< CCommandRequest > request =
      rstl::make_ncrc_ptr< CCommandRequest >(nullptr, nullptr);
  request->SetId(
      NFileSystem::delete_file_async(path, 1, request->GetOnComplete(), request.get()));
  return rstl::ncrc_ptr< CFileSystemRequest >(request);
}

rstl::ncrc_ptr< CFileSystemRequest > CGameFile::AsyncFlushSaveData_NFS(const rstl::string& path) {
  CMemory::COverrideAllocationHintPusher hint(IAllocator::kHI_Object);
  rstl::ncrc_ptr< CCommandRequest > request =
      rstl::make_ncrc_ptr< CCommandRequest >(nullptr, nullptr);
  request->SetId(
      NFileSystem::flush_save_data_async(path, 1, request->GetOnComplete(), request.get()));
  return rstl::ncrc_ptr< CFileSystemRequest >(request);
}

size_t CGameFile::GetFilePosition() const { return mPosition; }

size_t CGameFile::GetFileSize() const {
  ulong size = 0;
  return NFileSystem::get_file_size(&size, mHandle, 1) == NGameFile::kR_Success ? size : 0;
}

int CGameFile::GetReadAlignment() const { return NFileSystem::get_read_alignment_for_file(mPath); }

int CGameFile::GetWriteAlignment() const {
  return NFileSystem::get_write_alignment_for_file(mPath);
}

bool CGameFile::FileExistsInCache_NFS(const rstl::string& path) {
  const CFileSystemCache* cache = NGameFile::get_file_system_cache();
  return cache != nullptr && cache->GetFileExists(path);
}

bool CGameFile::OpenDir(const rstl::string& path, NGameFile::SFSDir& dir) {
  dir = NGameFile::SFSDir();
  dir.mPath = path;
  if (NFileSystem::open_directory(dir.mHandle, path) != NGameFile::kR_Success) {
    return false;
  }
  if (NFileSystem::get_directory_entry_count(&dir.mCount, dir.mHandle, NGameFile::kDM_All, 1) !=
      NGameFile::kR_Success) {
    NFileSystem::close_directory(dir.mHandle, 1);
    return false;
  }
  return true;
}

bool CGameFile::ReadDir(NGameFile::SFSDir& dir, NGameFile::SFSDirEntry& entry, ulong index) {
  return NFileSystem::read_directory(&entry, dir.mHandle, index, NGameFile::kDM_All, 1) ==
         NGameFile::kR_Success;
}

bool CGameFile::CloseDir(NGameFile::SFSDir& dir) {
  return !NFileSystem::is_directory_open(dir.mHandle) ||
         NFileSystem::close_directory(dir.mHandle, 1) == NGameFile::kR_Success;
}

rstl::ncrc_ptr< CFileSystemRequest > CGameFile::OpenDirAsync(const rstl::string& path,
                                                             NGameFile::SFSDir& dir) {
  dir.mCount = 0;
  dir.mPath = path;
  if (NFileSystem::open_directory(dir.mHandle, path) != NGameFile::kR_Success) {
    return rstl::ncrc_ptr< CFileSystemRequest >();
  }
  CMemory::COverrideAllocationHintPusher hint(IAllocator::kHI_Object);
  rstl::ncrc_ptr< CCommandRequest > request =
      rstl::make_ncrc_ptr< CCommandRequest >(nullptr, nullptr);
  request->SetId(NFileSystem::get_directory_entry_count_async(
      &dir.mCount, dir.mHandle, NGameFile::kDM_All, 1, request->GetOnComplete(), request.get()));
  return rstl::ncrc_ptr< CFileSystemRequest >(request);
}

rstl::ncrc_ptr< CFileSystemRequest > CGameFile::ReadDirAsync(NGameFile::SFSDir& dir,
                                                             NGameFile::SFSDirEntry& entry,
                                                             ulong index) {
  CMemory::COverrideAllocationHintPusher hint(IAllocator::kHI_Object);
  rstl::ncrc_ptr< CCommandRequest > request =
      rstl::make_ncrc_ptr< CCommandRequest >(nullptr, nullptr);
  request->SetId(NFileSystem::read_directory_async(&entry, dir.mHandle, index, NGameFile::kDM_All,
                                                   1, request->GetOnComplete(), request.get()));
  return rstl::ncrc_ptr< CFileSystemRequest >(request);
}

rstl::ncrc_ptr< CFileSystemRequest > CGameFile::CloseDirAsync(NGameFile::SFSDir& dir) {
  CMemory::COverrideAllocationHintPusher hint(IAllocator::kHI_Object);
  rstl::ncrc_ptr< CCommandRequest > request =
      rstl::make_ncrc_ptr< CCommandRequest >(nullptr, nullptr);
  request->SetId(NFileSystem::close_directory_async(dir.mHandle, 1, request->GetOnComplete(),
                                                    request.get()));
  return rstl::ncrc_ptr< CFileSystemRequest >(request);
}

rstl::string CGameFile::GetFileName() const { return mPath; }

#include "Kyoto/FileSystem/NFileSystem.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/FileSystem/CFSManager.hpp"
#include "Kyoto/FileSystem/CFSRequest.hpp"
#include "Kyoto/FileSystem/NFSUtility.hpp"

static const ulong kInvalidHandle = ~0ul;

static bool sMounted;
static CFSManager* spManager;

static void StoreResult(const NGameFile::EResult& result, void* context) {
  if (context != nullptr) {
    *static_cast< NGameFile::EResult* >(context) = result;
  }
}

static inline void DeleteCompleted() {
  CFSList completed;
  spManager->Clean(completed);
  while (!completed.IsEmpty()) {
    IFSNode* request = completed.Front();
    completed.PopFront();
    __builtin_assume(request != nullptr);
    delete request;
  }
}

namespace NFileSystem {

void init(COsContext& context) {
  if (spManager != nullptr) {
    return;
  }
  NFSUtility::init(context);
  NFSUtility::mount(context);
  NFSUtility::create_devices(context);
  spManager = new ("NA", nullptr, IAllocator::kHI_None, IAllocator::kCA_FileSystem) CFSManager();
  sMounted = true;
}

bool is_init() { return spManager != nullptr; }

void update() {
  spManager->Update();
  DeleteCompleted();
}

void print() {
  if (spManager != nullptr) {
    spManager->Print();
  }
}

void shutdown() {
  if (spManager == nullptr) {
    return;
  }
  if (!sMounted) {
    spManager->Resume();
    sMounted = true;
  }
  spManager->Flush();
  DeleteCompleted();
  delete spManager;
  spManager = nullptr;
  NFSUtility::destroy_devices();
  NFSUtility::unmount();
  NFSUtility::shutdown();
  sMounted = false;
}

void suspend_and_unmount() {
  if (spManager != nullptr && sMounted) {
    spManager->Suspend();
    sMounted = false;
    NFSUtility::unmount();
  }
}

void mount_and_resume(COsContext& context) {
  if (spManager != nullptr && !sMounted) {
    NFSUtility::mount(context);
    spManager->Resume();
    sMounted = true;
  }
}

bool is_host_mounted() { return NFSUtility::is_host_mounted(); }

bool is_sd_mounted() { return NFSUtility::is_sd_mounted(); }

rstl::string build_os_path(const rstl::string& path) {
  char* buf = static_cast< char* >(__builtin_alloca(NFSUtility::get_max_path_length()));
  return rstl::string(NFSUtility::build_os_path(buf, path, NFSUtility::get_max_path_length()));
}

rstl::string build_host_path(const rstl::string& path) {
  char* buf = static_cast< char* >(__builtin_alloca(NFSUtility::get_max_path_length()));
  return rstl::string(NFSUtility::build_host_path(buf, path, NFSUtility::get_max_path_length()));
}

rstl::string build_root_path() {
  char* buf = static_cast< char* >(__builtin_alloca(NFSUtility::get_max_path_length()));
  return rstl::string(NFSUtility::build_root_path(buf, NFSUtility::get_max_path_length()));
}

int get_read_alignment_for_file(const rstl::string& path) {
  return NFSUtility::get_read_alignment_for_file(path);
}

int get_write_alignment_for_file(const rstl::string& path) {
  return NFSUtility::get_write_alignment_for_file(path);
}

NGameFile::EResult open_directory(ulong& handle, const rstl::string& path) {
  handle = NFSUtility::build_handle(path);
  CFSRequestOpenDirectory* request =
      new CFSRequestOpenDirectory(handle, path, 0, nullptr, nullptr);
  spManager->IssueRequest(*request, NFSUtility::device(handle));
  return NGameFile::kR_Success;
}

bool is_directory_open(const ulong& handle) { return handle != kInvalidHandle; }

NGameFile::EResult open_file(ulong& handle, const rstl::string& path) {
  handle = NFSUtility::build_handle(path);
  CFSRequestOpenFile* request = new CFSRequestOpenFile(handle, path, 0, nullptr, nullptr);
  spManager->IssueRequest(*request, NFSUtility::device(handle));
  return NGameFile::kR_Success;
}

bool is_file_open(const ulong& handle) { return handle != kInvalidHandle; }

NGameFile::EResult clean(const rstl::string& path) {
  CFSRequestClean* request = new CFSRequestClean(path, 2, nullptr, nullptr);
  spManager->IssueRequest(*request, NFSUtility::device(path));
  return NGameFile::kR_Success;
}

NGameFile::EResult read_directory(NGameFile::SFSDirEntry* entry, const ulong& handle, ulong index,
                                  NGameFile::EDirMode mode, ulong priority) {
  NGameFile::EResult result;
  CFSCommandReadDirectory command(entry, handle, index, mode, priority, &StoreResult, &result);
  spManager->RunCommand(command, NFSUtility::device(handle));
  return result;
}

NGameFile::EResult get_directory_entry_count(ulong* count, const ulong& handle,
                                             NGameFile::EDirMode mode, ulong priority) {
  NGameFile::EResult result;
  CFSCommandGetDirectoryEntryCount command(count, handle, mode, priority, &StoreResult, &result);
  spManager->RunCommand(command, NFSUtility::device(handle));
  return result;
}

NGameFile::EResult close_directory(const ulong& handle, ulong priority) {
  NGameFile::EResult result;
  CFSCommandCloseDirectory command(handle, priority, &StoreResult, &result);
  spManager->RunCommand(command, NFSUtility::device(handle));
  const_cast< ulong& >(handle) = kInvalidHandle;
  return result;
}

NGameFile::EResult read_file(ulong* readLen, const ulong& handle, ulong offset, void* dest,
                             ulong len, ulong priority) {
  NGameFile::EResult result;
  CFSCommandReadFile command(readLen, handle, offset, dest, len, priority, &StoreResult, &result);
  spManager->RunCommand(command, NFSUtility::device(handle));
  return result;
}

NGameFile::EResult write_file(const ulong& handle, ulong offset, const void* src, ulong len,
                              ulong priority) {
  NGameFile::EResult result;
  CFSCommandWriteFile command(handle, offset, src, len, priority, &StoreResult, &result);
  spManager->RunCommand(command, NFSUtility::device(handle));
  return result;
}

NGameFile::EResult flush_file(const ulong& handle, ulong priority) {
  NGameFile::EResult result;
  CFSCommandFlushFile command(handle, priority, &StoreResult, &result);
  spManager->RunCommand(command, NFSUtility::device(handle));
  return result;
}

NGameFile::EResult set_file_size(const ulong& handle, ulong size, ulong priority) {
  NGameFile::EResult result;
  CFSCommandSetFileSize command(handle, size, priority, &StoreResult, &result);
  spManager->RunCommand(command, NFSUtility::device(handle));
  return result;
}

NGameFile::EResult get_file_size(ulong* size, const ulong& handle, ulong priority) {
  NGameFile::EResult result;
  CFSCommandGetFileSize command(size, handle, priority, &StoreResult, &result);
  spManager->RunCommand(command, NFSUtility::device(handle));
  return result;
}

NGameFile::EResult close_file(const ulong& handle, ulong priority) {
  NGameFile::EResult result;
  CFSCommandCloseFile command(handle, priority, &StoreResult, &result);
  spManager->RunCommand(command, NFSUtility::device(handle));
  const_cast< ulong& >(handle) = kInvalidHandle;
  return result;
}

NGameFile::EResult delete_file(const rstl::string& path, ulong priority) {
  NGameFile::EResult result;
  CFSCommandDeleteFile command(path, priority, &StoreResult, &result);
  spManager->RunCommand(command, NFSUtility::device(path));
  return result;
}

NGameFile::EResult delete_directory(const rstl::string& path, ulong priority) {
  NGameFile::EResult result;
  CFSCommandDeleteDirectory command(path, priority, &StoreResult, &result);
  spManager->RunCommand(command, NFSUtility::device(path));
  return result;
}

NGameFile::EResult delete_directory_recursively(const rstl::string& path, ulong priority) {
  NGameFile::EResult result;
  CFSCommandDeleteDirectoryRecursively command(path, priority, &StoreResult, &result);
  spManager->RunCommand(command, NFSUtility::device(path));
  return result;
}

NGameFile::EResult rename_file(const rstl::string& from, const rstl::string& to, ulong priority) {
  NGameFile::EResult result;
  CFSCommandRenameFile command(from, to, priority, &StoreResult, &result);
  spManager->RunCommand(command, NFSUtility::device(from));
  return result;
}

NGameFile::EResult rename_directory(const rstl::string& from, const rstl::string& to,
                                    ulong priority) {
  NGameFile::EResult result;
  CFSCommandRenameDirectory command(from, to, priority, &StoreResult, &result);
  spManager->RunCommand(command, NFSUtility::device(from));
  return result;
}

NGameFile::EResult flush_save_data(const rstl::string& path, ulong priority) {
  NGameFile::EResult result;
  CFSCommandFlushSaveData command(path, priority, &StoreResult, &result);
  spManager->RunCommand(command, NFSUtility::device(path));
  return result;
}

NGameFile::EResult get_entry_type(NGameFile::EEntryType* type, const rstl::string& path,
                                  ulong priority) {
  NGameFile::EResult result;
  CFSCommandGetEntryType command(type, path, priority, &StoreResult, &result);
  spManager->RunCommand(command, NFSUtility::device(path));
  return result;
}

NGameFile::EResult get_path_exists(bool* exists, const rstl::string& path, ulong priority) {
  NGameFile::EResult result;
  CFSCommandGetPathExists command(exists, path, priority, &StoreResult, &result);
  spManager->RunCommand(command, NFSUtility::device(path));
  return result;
}

NGameFile::EResult get_modified_time(long* time, const rstl::string& path, ulong priority) {
  NGameFile::EResult result;
  CFSCommandGetModifiedTime command(time, path, priority, &StoreResult, &result);
  spManager->RunCommand(command, NFSUtility::device(path));
  return result;
}

NGameFile::EResult create_entry_recursively(const rstl::string& path, NGameFile::EEntryType type,
                                            ulong priority) {
  NGameFile::EResult result;
  CFSCommandCreateEntryRecursively command(path, type, priority, &StoreResult, &result);
  spManager->RunCommand(command, NFSUtility::device(path));
  return result;
}

CFSId read_directory_async(NGameFile::SFSDirEntry* entry, const ulong& handle, ulong index,
                           NGameFile::EDirMode mode, ulong priority,
                           const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                           void* context) {
  CFSRequestReadDirectory* request =
      new CFSRequestReadDirectory(entry, handle, index, mode, priority, callback, context);
  return spManager->IssueRequest(*request, NFSUtility::device(handle));
}

CFSId get_directory_entry_count_async(ulong* count, const ulong& handle, NGameFile::EDirMode mode,
                                      ulong priority,
                                      const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                                      void* context) {
  CFSRequestGetDirectoryEntryCount* request =
      new CFSRequestGetDirectoryEntryCount(count, handle, mode, priority, callback, context);
  return spManager->IssueRequest(*request, NFSUtility::device(handle));
}

CFSId close_directory_async(const ulong& handle, ulong priority,
                            const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                            void* context) {
  CFSRequestCloseDirectory* request =
      new CFSRequestCloseDirectory(handle, priority, callback, context);
  const CFSId id = spManager->IssueRequest(*request, NFSUtility::device(handle));
  const_cast< ulong& >(handle) = kInvalidHandle;
  return id;
}

CFSId read_file_async(ulong* readLen, const ulong& handle, ulong offset, void* dest, ulong len,
                      ulong priority,
                      const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                      void* context) {
  CFSRequestReadFile* request = new CFSRequestReadFile(readLen, handle, offset, dest, len, priority,
                                                       callback, context);
  return spManager->IssueRequest(*request, NFSUtility::device(handle));
}

CFSId write_file_async(const ulong& handle, ulong offset, const void* src, ulong len,
                       ulong priority,
                       const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                       void* context) {
  CFSRequestWriteFile* request = new CFSRequestWriteFile(handle, offset, src, len, priority,
                                                         callback, context);
  return spManager->IssueRequest(*request, NFSUtility::device(handle));
}

CFSId flush_file_async(const ulong& handle, ulong priority,
                       const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                       void* context) {
  CFSRequestFlushFile* request = new CFSRequestFlushFile(handle, priority, callback, context);
  return spManager->IssueRequest(*request, NFSUtility::device(handle));
}

CFSId set_file_size_async(const ulong& handle, ulong size, ulong priority,
                          const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                          void* context) {
  CFSRequestSetFileSize* request =
      new CFSRequestSetFileSize(handle, size, priority, callback, context);
  return spManager->IssueRequest(*request, NFSUtility::device(handle));
}

CFSId get_file_size_async(ulong* size, const ulong& handle, ulong priority,
                          const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                          void* context) {
  CFSRequestGetFileSize* request =
      new CFSRequestGetFileSize(size, handle, priority, callback, context);
  return spManager->IssueRequest(*request, NFSUtility::device(handle));
}

CFSId close_file_async(const ulong& handle, ulong priority,
                       const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                       void* context) {
  CFSRequestCloseFile* request = new CFSRequestCloseFile(handle, priority, callback, context);
  const CFSId id = spManager->IssueRequest(*request, NFSUtility::device(handle));
  const_cast< ulong& >(handle) = kInvalidHandle;
  return id;
}

CFSId delete_file_async(const rstl::string& path, ulong priority,
                        const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                        void* context) {
  CFSRequestDeleteFile* request = new CFSRequestDeleteFile(path, priority, callback, context);
  return spManager->IssueRequest(*request, NFSUtility::device(path));
}

CFSId delete_directory_async(const rstl::string& path, ulong priority,
                             const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                             void* context) {
  CFSRequestDeleteDirectory* request =
      new CFSRequestDeleteDirectory(path, priority, callback, context);
  return spManager->IssueRequest(*request, NFSUtility::device(path));
}

CFSId delete_directory_recursively_async(const rstl::string& path, ulong priority,
                                         const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                                         void* context) {
  CFSRequestDeleteDirectoryRecursively* request =
      new CFSRequestDeleteDirectoryRecursively(path, priority, callback, context);
  return spManager->IssueRequest(*request, NFSUtility::device(path));
}

CFSId rename_file_async(const rstl::string& from, const rstl::string& to, ulong priority,
                        const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                        void* context) {
  CFSRequestRenameFile* request = new CFSRequestRenameFile(from, to, priority, callback, context);
  return spManager->IssueRequest(*request, NFSUtility::device(from));
}

CFSId rename_directory_async(const rstl::string& from, const rstl::string& to, ulong priority,
                             const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                             void* context) {
  CFSRequestRenameDirectory* request =
      new CFSRequestRenameDirectory(from, to, priority, callback, context);
  return spManager->IssueRequest(*request, NFSUtility::device(from));
}

CFSId flush_save_data_async(const rstl::string& path, ulong priority,
                            const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                            void* context) {
  CFSRequestFlushSaveData* request =
      new CFSRequestFlushSaveData(path, priority, callback, context);
  return spManager->IssueRequest(*request, NFSUtility::device(path));
}

CFSId get_entry_type_async(NGameFile::EEntryType* type, const rstl::string& path, ulong priority,
                           const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                           void* context) {
  CFSRequestGetEntryType* request =
      new CFSRequestGetEntryType(type, path, priority, callback, context);
  return spManager->IssueRequest(*request, NFSUtility::device(path));
}

bool cancel(const CFSId& id) { return spManager->Cancel(id); }

bool wait(const CFSId& id) { return spManager->Wait(id); }

bool is_complete(const CFSId& id) {
  DeleteCompleted();
  return spManager->IsComplete(id);
}

} // namespace NFileSystem

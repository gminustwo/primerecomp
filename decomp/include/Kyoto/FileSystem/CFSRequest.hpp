#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/FileSystem/CFSCommand.hpp"
#include "rstl/TSignal.hpp"

// A command that is issued rather than run: the caller goes on, and a device's list keeps the
// request until NFileSystem deletes it.
class CFSRequest : public IFSRequest {
public:
  inline CFSRequest(const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                    void* context)
  : mCallback(callback), mContext(context), mError(false), mComplete(false) {}
  ~CFSRequest() override;

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::kCA_FileSystem, nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

  SFSHook& Hook() override { return mHook; }
  const SFSHook& Hook() const override { return mHook; }
  bool HasError() const override;
  bool IsComplete() const override;
  bool Compare(const CFSId& id) const override;
  virtual CFSCommand& Command() = 0;
  virtual const CFSCommand& GetCommand() const = 0;

  CFSId Issue(IFSWorker& worker);

protected:
  static void StaticCallback(const NGameFile::EResult& result, void* self);

private:
  void InstanceCallback(const NGameFile::EResult& result);

  const TFunctorR< void, const NGameFile::EResult&, void* >* mCallback; // may be null
  void* mContext;
  bool mError;
  bool mComplete;
  SFSHook mHook;
};
CHECK_SIZEOF(CFSRequest, 0x30);

class CFSRequestOpenDirectory : public CFSRequest {
public:
  inline CFSRequestOpenDirectory(ulong handle, const rstl::string& path, ulong priority,
                                 const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                                 void* context)
  : CFSRequest(callback, context)
  , mCommand(handle, path, priority, &CFSRequest::StaticCallback, this) {}

  CFSCommand& Command() override { return mCommand; }
  const CFSCommand& GetCommand() const override { return mCommand; }

private:
  CFSCommandOpenDirectory mCommand;
};
CHECK_SIZEOF(CFSRequestOpenDirectory, 0x88);

class CFSRequestOpenFile : public CFSRequest {
public:
  inline CFSRequestOpenFile(ulong handle, const rstl::string& path, ulong priority,
                            const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                            void* context)
  : CFSRequest(callback, context)
  , mCommand(handle, path, priority, &CFSRequest::StaticCallback, this) {}

  CFSCommand& Command() override { return mCommand; }
  const CFSCommand& GetCommand() const override { return mCommand; }

private:
  CFSCommandOpenFile mCommand;
};
CHECK_SIZEOF(CFSRequestOpenFile, 0x88);

class CFSRequestClean : public CFSRequest {
public:
  inline CFSRequestClean(const rstl::string& path, ulong priority,
                         const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                         void* context)
  : CFSRequest(callback, context)
  , mCommand(path, priority, &CFSRequest::StaticCallback, this) {}

  CFSCommand& Command() override { return mCommand; }
  const CFSCommand& GetCommand() const override { return mCommand; }

private:
  CFSCommandClean mCommand;
};
CHECK_SIZEOF(CFSRequestClean, 0x80);

class CFSRequestReadDirectory : public CFSRequest {
public:
  inline CFSRequestReadDirectory(NGameFile::SFSDirEntry* entry, ulong handle, ulong index,
                                 NGameFile::EDirMode mode, ulong priority,
                                 const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                                 void* context)
  : CFSRequest(callback, context)
  , mCommand(entry, handle, index, mode, priority, &CFSRequest::StaticCallback, this) {}

  CFSCommand& Command() override { return mCommand; }
  const CFSCommand& GetCommand() const override { return mCommand; }

private:
  CFSCommandReadDirectory mCommand;
};
CHECK_SIZEOF(CFSRequestReadDirectory, 0x88);

class CFSRequestGetDirectoryEntryCount : public CFSRequest {
public:
  inline CFSRequestGetDirectoryEntryCount(ulong* count, ulong handle, NGameFile::EDirMode mode,
                                          ulong priority,
                                          const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                                          void* context)
  : CFSRequest(callback, context)
  , mCommand(count, handle, mode, priority, &CFSRequest::StaticCallback, this) {}

  CFSCommand& Command() override { return mCommand; }
  const CFSCommand& GetCommand() const override { return mCommand; }

private:
  CFSCommandGetDirectoryEntryCount mCommand;
};
CHECK_SIZEOF(CFSRequestGetDirectoryEntryCount, 0x80);

class CFSRequestCloseDirectory : public CFSRequest {
public:
  inline CFSRequestCloseDirectory(ulong handle, ulong priority,
                                  const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                                  void* context)
  : CFSRequest(callback, context)
  , mCommand(handle, priority, &CFSRequest::StaticCallback, this) {}

  CFSCommand& Command() override { return mCommand; }
  const CFSCommand& GetCommand() const override { return mCommand; }

private:
  CFSCommandCloseDirectory mCommand;
};
CHECK_SIZEOF(CFSRequestCloseDirectory, 0x70);

class CFSRequestReadFile : public CFSRequest {
public:
  inline CFSRequestReadFile(ulong* readLen, ulong handle, ulong offset, void* dest, ulong len,
                            ulong priority,
                            const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                            void* context)
  : CFSRequest(callback, context)
  , mCommand(readLen, handle, offset, dest, len, priority, &CFSRequest::StaticCallback, this) {}

  CFSCommand& Command() override { return mCommand; }
  const CFSCommand& GetCommand() const override { return mCommand; }

private:
  CFSCommandReadFile mCommand;
};
CHECK_SIZEOF(CFSRequestReadFile, 0x98);

class CFSRequestWriteFile : public CFSRequest {
public:
  inline CFSRequestWriteFile(ulong handle, ulong offset, const void* src, ulong len, ulong priority,
                             const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                             void* context)
  : CFSRequest(callback, context)
  , mCommand(handle, offset, src, len, priority, &CFSRequest::StaticCallback, this) {}

  CFSCommand& Command() override { return mCommand; }
  const CFSCommand& GetCommand() const override { return mCommand; }

private:
  CFSCommandWriteFile mCommand;
};
CHECK_SIZEOF(CFSRequestWriteFile, 0x88);

class CFSRequestFlushFile : public CFSRequest {
public:
  inline CFSRequestFlushFile(ulong handle, ulong priority,
                             const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                             void* context)
  : CFSRequest(callback, context)
  , mCommand(handle, priority, &CFSRequest::StaticCallback, this) {}

  CFSCommand& Command() override { return mCommand; }
  const CFSCommand& GetCommand() const override { return mCommand; }

private:
  CFSCommandFlushFile mCommand;
};
CHECK_SIZEOF(CFSRequestFlushFile, 0x70);

class CFSRequestSetFileSize : public CFSRequest {
public:
  inline CFSRequestSetFileSize(ulong handle, ulong size, ulong priority,
                               const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                               void* context)
  : CFSRequest(callback, context)
  , mCommand(handle, size, priority, &CFSRequest::StaticCallback, this) {}

  CFSCommand& Command() override { return mCommand; }
  const CFSCommand& GetCommand() const override { return mCommand; }

private:
  CFSCommandSetFileSize mCommand;
};
CHECK_SIZEOF(CFSRequestSetFileSize, 0x78);

class CFSRequestGetFileSize : public CFSRequest {
public:
  inline CFSRequestGetFileSize(ulong* size, ulong handle, ulong priority,
                               const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                               void* context)
  : CFSRequest(callback, context)
  , mCommand(size, handle, priority, &CFSRequest::StaticCallback, this) {}

  CFSCommand& Command() override { return mCommand; }
  const CFSCommand& GetCommand() const override { return mCommand; }

private:
  CFSCommandGetFileSize mCommand;
};
CHECK_SIZEOF(CFSRequestGetFileSize, 0x78);

class CFSRequestCloseFile : public CFSRequest {
public:
  inline CFSRequestCloseFile(ulong handle, ulong priority,
                             const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                             void* context)
  : CFSRequest(callback, context)
  , mCommand(handle, priority, &CFSRequest::StaticCallback, this) {}

  CFSCommand& Command() override { return mCommand; }
  const CFSCommand& GetCommand() const override { return mCommand; }

private:
  CFSCommandCloseFile mCommand;
};
CHECK_SIZEOF(CFSRequestCloseFile, 0x70);

class CFSRequestDeleteFile : public CFSRequest {
public:
  inline CFSRequestDeleteFile(const rstl::string& path, ulong priority,
                              const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                              void* context)
  : CFSRequest(callback, context)
  , mCommand(path, priority, &CFSRequest::StaticCallback, this) {}

  CFSCommand& Command() override { return mCommand; }
  const CFSCommand& GetCommand() const override { return mCommand; }

private:
  CFSCommandDeleteFile mCommand;
};
CHECK_SIZEOF(CFSRequestDeleteFile, 0x80);

class CFSRequestDeleteDirectory : public CFSRequest {
public:
  inline CFSRequestDeleteDirectory(const rstl::string& path, ulong priority,
                                   const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                                   void* context)
  : CFSRequest(callback, context)
  , mCommand(path, priority, &CFSRequest::StaticCallback, this) {}

  CFSCommand& Command() override { return mCommand; }
  const CFSCommand& GetCommand() const override { return mCommand; }

private:
  CFSCommandDeleteDirectory mCommand;
};
CHECK_SIZEOF(CFSRequestDeleteDirectory, 0x80);

class CFSRequestDeleteDirectoryRecursively : public CFSRequest {
public:
  inline CFSRequestDeleteDirectoryRecursively(const rstl::string& path, ulong priority,
                                              const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                                              void* context)
  : CFSRequest(callback, context)
  , mCommand(path, priority, &CFSRequest::StaticCallback, this) {}

  CFSCommand& Command() override { return mCommand; }
  const CFSCommand& GetCommand() const override { return mCommand; }

private:
  CFSCommandDeleteDirectoryRecursively mCommand;
};
CHECK_SIZEOF(CFSRequestDeleteDirectoryRecursively, 0x80);

class CFSRequestRenameFile : public CFSRequest {
public:
  inline CFSRequestRenameFile(const rstl::string& from, const rstl::string& to, ulong priority,
                              const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                              void* context)
  : CFSRequest(callback, context)
  , mCommand(from, to, priority, &CFSRequest::StaticCallback, this) {}

  CFSCommand& Command() override { return mCommand; }
  const CFSCommand& GetCommand() const override { return mCommand; }

private:
  CFSCommandRenameFile mCommand;
};
CHECK_SIZEOF(CFSRequestRenameFile, 0x98);

class CFSRequestRenameDirectory : public CFSRequest {
public:
  inline CFSRequestRenameDirectory(const rstl::string& from, const rstl::string& to, ulong priority,
                                   const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                                   void* context)
  : CFSRequest(callback, context)
  , mCommand(from, to, priority, &CFSRequest::StaticCallback, this) {}

  CFSCommand& Command() override { return mCommand; }
  const CFSCommand& GetCommand() const override { return mCommand; }

private:
  CFSCommandRenameDirectory mCommand;
};
CHECK_SIZEOF(CFSRequestRenameDirectory, 0x98);

class CFSRequestFlushSaveData : public CFSRequest {
public:
  inline CFSRequestFlushSaveData(const rstl::string& path, ulong priority,
                                 const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                                 void* context)
  : CFSRequest(callback, context)
  , mCommand(path, priority, &CFSRequest::StaticCallback, this) {}

  CFSCommand& Command() override { return mCommand; }
  const CFSCommand& GetCommand() const override { return mCommand; }

private:
  CFSCommandFlushSaveData mCommand;
};
CHECK_SIZEOF(CFSRequestFlushSaveData, 0x80);

class CFSRequestGetEntryType : public CFSRequest {
public:
  inline CFSRequestGetEntryType(NGameFile::EEntryType* type, const rstl::string& path,
                                ulong priority,
                                const TFunctorR< void, const NGameFile::EResult&, void* >* callback,
                                void* context)
  : CFSRequest(callback, context)
  , mCommand(type, path, priority, &CFSRequest::StaticCallback, this) {}

  CFSCommand& Command() override { return mCommand; }
  const CFSCommand& GetCommand() const override { return mCommand; }

private:
  CFSCommandGetEntryType mCommand;
};
CHECK_SIZEOF(CFSRequestGetEntryType, 0x88);

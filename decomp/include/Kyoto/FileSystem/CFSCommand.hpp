#pragma once

#include "Kyoto/FileSystem/CFSId.hpp"
#include "Kyoto/FileSystem/IFSInterfaces.hpp"
#include "Kyoto/FileSystem/NGameFile.hpp"
#include "rstl/string.hpp"

// Something for a device to do. Each does what the function of its name in NFSImmediate does.
class CFSCommand : public IFSCommand {
public:
  inline CFSCommand(ulong priority, void (*callback)(const NGameFile::EResult&, void*),
                    void* context)
  : mPriority(priority), mCallback(callback), mContext(context), mId(true) {}
  ~CFSCommand() override {}

  SFSHook& Hook() override { return mHook; }
  const SFSHook& Hook() const override { return mHook; }
  ulong Prioritize() override;
  bool Execute() override;
  void Cancel() override;
  void Print() const override;
  bool Compare(const CFSId& id) const override;
  // False when it has to run again.
  virtual bool operator()(NGameFile::EResult& result) = 0;

  inline const CFSId& GetId() const { return mId; }

private:
  ulong mPriority;
  void (*mCallback)(const NGameFile::EResult&, void*); // called once it's done
  void* mContext;
  CFSId mId;
  SFSHook mHook;
};
CHECK_SIZEOF(CFSCommand, 0x38);

class CFSCommandNoop : public CFSCommand {
public:
  inline CFSCommandNoop(ulong priority, void (*callback)(const NGameFile::EResult&, void*),
                        void* context)
  : CFSCommand(priority, callback, context) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;
};
CHECK_SIZEOF(CFSCommandNoop, 0x38);

class CFSCommandOpenDirectory : public CFSCommand {
public:
  inline CFSCommandOpenDirectory(ulong handle, const rstl::string& path, ulong priority,
                                 void (*callback)(const NGameFile::EResult&, void*), void* context)
  : CFSCommand(priority, callback, context), mHandle(handle), mPath(path) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;

private:
  ulong mHandle;
  rstl::string mPath;
};
CHECK_SIZEOF(CFSCommandOpenDirectory, 0x58);

class CFSCommandReadDirectory : public CFSCommand {
public:
  inline CFSCommandReadDirectory(NGameFile::SFSDirEntry* entry, ulong handle, ulong index,
                                 NGameFile::EDirMode mode, ulong priority,
                                 void (*callback)(const NGameFile::EResult&, void*), void* context)
  : CFSCommand(priority, callback, context)
  , mEntry(entry), mHandle(handle), mIndex(index), mMode(mode) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;

private:
  NGameFile::SFSDirEntry* mEntry;
  ulong mHandle;
  ulong mIndex;
  NGameFile::EDirMode mMode;
};
CHECK_SIZEOF(CFSCommandReadDirectory, 0x58);

class CFSCommandGetDirectoryEntryCount : public CFSCommand {
public:
  inline CFSCommandGetDirectoryEntryCount(ulong* count, ulong handle, NGameFile::EDirMode mode,
                                          ulong priority,
                                          void (*callback)(const NGameFile::EResult&, void*),
                                          void* context)
  : CFSCommand(priority, callback, context), mCount(count), mHandle(handle), mMode(mode) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;

private:
  ulong* mCount;
  ulong mHandle;
  NGameFile::EDirMode mMode;
};
CHECK_SIZEOF(CFSCommandGetDirectoryEntryCount, 0x50);

class CFSCommandCloseDirectory : public CFSCommand {
public:
  inline CFSCommandCloseDirectory(ulong handle, ulong priority,
                                  void (*callback)(const NGameFile::EResult&, void*), void* context)
  : CFSCommand(priority, callback, context), mHandle(handle) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;

private:
  ulong mHandle;
};
CHECK_SIZEOF(CFSCommandCloseDirectory, 0x40);

class CFSCommandOpenFile : public CFSCommand {
public:
  inline CFSCommandOpenFile(ulong handle, const rstl::string& path, ulong priority,
                            void (*callback)(const NGameFile::EResult&, void*), void* context)
  : CFSCommand(priority, callback, context), mHandle(handle), mPath(path) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;

private:
  ulong mHandle;
  rstl::string mPath;
};
CHECK_SIZEOF(CFSCommandOpenFile, 0x58);

class CFSCommandReadFile : public CFSCommand {
public:
  inline CFSCommandReadFile(ulong* readLen, ulong handle, ulong offset, void* dest, ulong len,
                            ulong priority, void (*callback)(const NGameFile::EResult&, void*),
                            void* context)
  : CFSCommand(priority, callback, context)
  , mReadLen(readLen), mHandle(handle), mOffset(offset), mDest(dest), mLen(len), mDone(0) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;

private:
  ulong* mReadLen; // may be null
  ulong mHandle;
  ulong mOffset;
  void* mDest;
  ulong mLen;
  ulong mDone;
};
CHECK_SIZEOF(CFSCommandReadFile, 0x68);

class CFSCommandWriteFile : public CFSCommand {
public:
  inline CFSCommandWriteFile(ulong handle, ulong offset, const void* src, ulong len, ulong priority,
                             void (*callback)(const NGameFile::EResult&, void*), void* context)
  : CFSCommand(priority, callback, context)
  , mHandle(handle), mOffset(offset), mSrc(src), mLen(len) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;

private:
  ulong mHandle;
  ulong mOffset;
  const void* mSrc;
  ulong mLen;
};
CHECK_SIZEOF(CFSCommandWriteFile, 0x58);

class CFSCommandFlushFile : public CFSCommand {
public:
  inline CFSCommandFlushFile(ulong handle, ulong priority,
                             void (*callback)(const NGameFile::EResult&, void*), void* context)
  : CFSCommand(priority, callback, context), mHandle(handle) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;

private:
  ulong mHandle;
};
CHECK_SIZEOF(CFSCommandFlushFile, 0x40);

class CFSCommandSetFileSize : public CFSCommand {
public:
  inline CFSCommandSetFileSize(ulong handle, ulong size, ulong priority,
                               void (*callback)(const NGameFile::EResult&, void*), void* context)
  : CFSCommand(priority, callback, context), mHandle(handle), mSize(size) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;

private:
  ulong mHandle;
  ulong mSize;
};
CHECK_SIZEOF(CFSCommandSetFileSize, 0x48);

class CFSCommandGetFileSize : public CFSCommand {
public:
  inline CFSCommandGetFileSize(ulong* size, ulong handle, ulong priority,
                               void (*callback)(const NGameFile::EResult&, void*), void* context)
  : CFSCommand(priority, callback, context), mSize(size), mHandle(handle) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;

private:
  ulong* mSize;
  ulong mHandle;
};
CHECK_SIZEOF(CFSCommandGetFileSize, 0x48);

class CFSCommandCloseFile : public CFSCommand {
public:
  inline CFSCommandCloseFile(ulong handle, ulong priority,
                             void (*callback)(const NGameFile::EResult&, void*), void* context)
  : CFSCommand(priority, callback, context), mHandle(handle) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;

private:
  ulong mHandle;
};
CHECK_SIZEOF(CFSCommandCloseFile, 0x40);

class CFSCommandDeleteFile : public CFSCommand {
public:
  inline CFSCommandDeleteFile(const rstl::string& path, ulong priority,
                              void (*callback)(const NGameFile::EResult&, void*), void* context)
  : CFSCommand(priority, callback, context), mPath(path) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;

private:
  rstl::string mPath;
};
CHECK_SIZEOF(CFSCommandDeleteFile, 0x50);

class CFSCommandDeleteDirectory : public CFSCommand {
public:
  inline CFSCommandDeleteDirectory(const rstl::string& path, ulong priority,
                                   void (*callback)(const NGameFile::EResult&, void*),
                                   void* context)
  : CFSCommand(priority, callback, context), mPath(path) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;

private:
  rstl::string mPath;
};
CHECK_SIZEOF(CFSCommandDeleteDirectory, 0x50);

class CFSCommandDeleteDirectoryRecursively : public CFSCommand {
public:
  inline CFSCommandDeleteDirectoryRecursively(const rstl::string& path, ulong priority,
                                              void (*callback)(const NGameFile::EResult&, void*),
                                              void* context)
  : CFSCommand(priority, callback, context), mPath(path) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;

private:
  rstl::string mPath;
};
CHECK_SIZEOF(CFSCommandDeleteDirectoryRecursively, 0x50);

class CFSCommandRenameFile : public CFSCommand {
public:
  inline CFSCommandRenameFile(const rstl::string& from, const rstl::string& to, ulong priority,
                              void (*callback)(const NGameFile::EResult&, void*), void* context)
  : CFSCommand(priority, callback, context), mFrom(from), mTo(to) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;

private:
  rstl::string mFrom;
  rstl::string mTo;
};
CHECK_SIZEOF(CFSCommandRenameFile, 0x68);

class CFSCommandRenameDirectory : public CFSCommand {
public:
  inline CFSCommandRenameDirectory(const rstl::string& from, const rstl::string& to, ulong priority,
                                   void (*callback)(const NGameFile::EResult&, void*),
                                   void* context)
  : CFSCommand(priority, callback, context), mFrom(from), mTo(to) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;

private:
  rstl::string mFrom;
  rstl::string mTo;
};
CHECK_SIZEOF(CFSCommandRenameDirectory, 0x68);

class CFSCommandFlushSaveData : public CFSCommand {
public:
  inline CFSCommandFlushSaveData(const rstl::string& path, ulong priority,
                                 void (*callback)(const NGameFile::EResult&, void*), void* context)
  : CFSCommand(priority, callback, context), mPath(path) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;

private:
  rstl::string mPath;
};
CHECK_SIZEOF(CFSCommandFlushSaveData, 0x50);

class CFSCommandGetEntryType : public CFSCommand {
public:
  inline CFSCommandGetEntryType(NGameFile::EEntryType* type, const rstl::string& path,
                                ulong priority, void (*callback)(const NGameFile::EResult&, void*),
                                void* context)
  : CFSCommand(priority, callback, context), mType(type), mPath(path) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;

private:
  NGameFile::EEntryType* mType;
  rstl::string mPath;
};
CHECK_SIZEOF(CFSCommandGetEntryType, 0x58);

class CFSCommandGetPathExists : public CFSCommand {
public:
  inline CFSCommandGetPathExists(bool* exists, const rstl::string& path, ulong priority,
                                 void (*callback)(const NGameFile::EResult&, void*), void* context)
  : CFSCommand(priority, callback, context), mExists(exists), mPath(path) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;

private:
  bool* mExists;
  rstl::string mPath;
};
CHECK_SIZEOF(CFSCommandGetPathExists, 0x58);

class CFSCommandGetModifiedTime : public CFSCommand {
public:
  inline CFSCommandGetModifiedTime(long* time, const rstl::string& path, ulong priority,
                                   void (*callback)(const NGameFile::EResult&, void*),
                                   void* context)
  : CFSCommand(priority, callback, context), mTime(time), mPath(path) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;

private:
  long* mTime;
  rstl::string mPath;
};
CHECK_SIZEOF(CFSCommandGetModifiedTime, 0x58);

class CFSCommandCreateEntryRecursively : public CFSCommand {
public:
  inline CFSCommandCreateEntryRecursively(const rstl::string& path, NGameFile::EEntryType type,
                                          ulong priority,
                                          void (*callback)(const NGameFile::EResult&, void*),
                                          void* context)
  : CFSCommand(priority, callback, context), mPath(path), mType(type) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;

private:
  rstl::string mPath;
  NGameFile::EEntryType mType;
};
CHECK_SIZEOF(CFSCommandCreateEntryRecursively, 0x58);

class CFSCommandClean : public CFSCommand {
public:
  inline CFSCommandClean(const rstl::string& path, ulong priority,
                         void (*callback)(const NGameFile::EResult&, void*), void* context)
  : CFSCommand(priority, callback, context), mPath(path) {}

  void Print() const override;
  bool operator()(NGameFile::EResult& result) override;

private:
  rstl::string mPath;
};
CHECK_SIZEOF(CFSCommandClean, 0x50);

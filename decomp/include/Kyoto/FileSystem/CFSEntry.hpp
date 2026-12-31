#pragma once

#include "Kyoto/FileSystem/CFSList.hpp"
#include "Kyoto/FileSystem/NGameFile.hpp"

class IFSDirectory {
public:
  virtual ~IFSDirectory() {}
  virtual NGameFile::EResult Read(ulong* count, NGameFile::SFSDirEntry* entries, ulong maxCount,
                                  ulong index, NGameFile::EDirMode mode) = 0;
  virtual NGameFile::EResult GetEntryCount(ulong* count, NGameFile::EDirMode mode) = 0;
};

class IFSFile {
public:
  virtual ~IFSFile() {}
  virtual NGameFile::EResult Read(ulong* readLen, ulong offset, void* dest, ulong len) = 0;
  virtual NGameFile::EResult Write(ulong offset, const void* src, ulong len) = 0;
  virtual NGameFile::EResult Flush() = 0;
  virtual NGameFile::EResult SetSize(ulong size) = 0;
  virtual NGameFile::EResult GetSize(ulong* size) = 0;
};

// Something open: a directory or a file. Where its path and the system's handle are is up to the
// classes at the end.
class CFSEntry : public IFSNode {
public:
  explicit CFSEntry(const ulong& handle);
  ~CFSEntry() override;
  SFSHook& Hook() override { return mHook; }
  const SFSHook& Hook() const override { return mHook; }
  virtual const rstl::string& GetPath() = 0;
  virtual void* GetSystemHandle() = 0;
  virtual NGameFile::EResult Open() = 0;
  virtual void Close() = 0;

  // Opens it; false if that fails.
  bool Validate();
  void Invalidate();

  inline const ulong& GetHandle() const { return mHandle; }
  inline void AddRef() { ++mRefCount; }
  inline void DecRef() { --mRefCount; }
  inline int GetRefCount() const { return mRefCount; }

protected:
  ulong mHandle;
  int mRefCount;
  SFSHook mHook;
};
CHECK_SIZEOF(CFSEntry, 0x28);

#pragma once

#include "Kyoto/FileSystem/CFSEntry.hpp"

// The system's directories are open for one mode and only read forward; this opens it again when
// that isn't enough.
class CFSDirectory : public CFSEntry, public IFSDirectory {
public:
  explicit CFSDirectory(const ulong& handle);
  ~CFSDirectory() override {}
  NGameFile::EResult Read(ulong* count, NGameFile::SFSDirEntry* entries, ulong maxCount,
                          ulong index, NGameFile::EDirMode mode) override;
  NGameFile::EResult GetEntryCount(ulong* count, NGameFile::EDirMode mode) override;

protected:
  NGameFile::EResult ValidateMode(NGameFile::EDirMode mode);

  NGameFile::EDirMode mMode;
  ulong mIndex; // of the entry the system reads next
};
CHECK_SIZEOF(CFSDirectory, 0x40);

// Opening it creates it.
class CFSDirectoryWritable : public CFSDirectory {
public:
  explicit CFSDirectoryWritable(const ulong& handle);
  ~CFSDirectoryWritable() override {}
  NGameFile::EResult Open() override;
  void Close() override;
};

class CFSDirectoryReadOnly : public CFSDirectory {
public:
  explicit CFSDirectoryReadOnly(const ulong& handle);
  ~CFSDirectoryReadOnly() override {}
  NGameFile::EResult Open() override;
  void Close() override;
};

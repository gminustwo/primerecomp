#pragma once

#include "Kyoto/FileSystem/CFSEntry.hpp"

class CFSFile : public CFSEntry, public IFSFile {
public:
  explicit CFSFile(const ulong& handle);
  ~CFSFile() override {}
};
CHECK_SIZEOF(CFSFile, 0x30);

// Opening it creates it. The system's file is opened when it is first used, and again when reading
// follows writing or the other way around.
class CFSFileWritable : public CFSFile {
public:
  explicit CFSFileWritable(const ulong& handle);
  ~CFSFileWritable() override {}
  NGameFile::EResult Open() override;
  void Close() override;
  NGameFile::EResult Read(ulong* readLen, ulong offset, void* dest, ulong len) override;
  NGameFile::EResult Write(ulong offset, const void* src, ulong len) override;
  NGameFile::EResult Flush() override;
  NGameFile::EResult SetSize(ulong size) override;
  NGameFile::EResult GetSize(ulong* size) override;

private:
  enum EState {
    kS_New = -1, // the first write empties the file
    kS_Reading,
    kS_Writing,
    kS_Closed,
  };

  NGameFile::EResult SetClosed();
  NGameFile::EResult SetReading();
  NGameFile::EResult SetWriting();

  EState mState;
};

// Reads through the file system's read buffers.
class CFSFileReadOnly : public CFSFile {
public:
  explicit CFSFileReadOnly(const ulong& handle);
  ~CFSFileReadOnly() override {}
  NGameFile::EResult Open() override;
  void Close() override;
  NGameFile::EResult Read(ulong* readLen, ulong offset, void* dest, ulong len) override;
  NGameFile::EResult Write(ulong offset, const void* src, ulong len) override;
  NGameFile::EResult Flush() override;
  NGameFile::EResult SetSize(ulong size) override;
  NGameFile::EResult GetSize(ulong* size) override;

private:
  ulong mSize;
};

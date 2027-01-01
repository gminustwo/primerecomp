#pragma once

#include "Kyoto/FileSystem/NGameFile.hpp"
#include "types.h"

// Something a device does in its own thread. Whoever asked for it holds one of these.
class CFileSystemRequest {
public:
  virtual ~CFileSystemRequest();
  virtual void WaitUntilComplete() = 0;
  virtual bool IsComplete() const = 0;
  virtual bool IsSuccessful() const = 0;
  virtual bool PostCancelRequest() = 0;
  virtual NGameFile::EResult GetResult() const = 0;
};

// For what is already done.
class CDummyFileSystemRequest : public CFileSystemRequest {
public:
  CDummyFileSystemRequest();
  ~CDummyFileSystemRequest() override;
  void WaitUntilComplete() override;
  bool IsComplete() const override;
  bool IsSuccessful() const override;
  bool PostCancelRequest() override;
  NGameFile::EResult GetResult() const override;
};
CHECK_SIZEOF(CDummyFileSystemRequest, 0x8);

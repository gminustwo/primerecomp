#pragma once

#include "nn/os.hpp"
#include "types.h"

class CReaderWriterLock {
public:
  CReaderWriterLock();
  ~CReaderWriterLock();

  void AcquireReaderLock();
  void AcquireWriterLock();
  bool TryAcquireReaderLock();
  bool TryAcquireWriterLock();
  void ReleaseReaderLock();
  void ReleaseWriterLock();

private:
  nn::os::ReaderWriterLockType mLock;
};
CHECK_SIZEOF(CReaderWriterLock, 0x30);

class CScopedWriterLock {
public:
  inline explicit CScopedWriterLock(CReaderWriterLock& lock) : mLock(lock) {
    mLock.AcquireWriterLock();
  }
  inline ~CScopedWriterLock() { mLock.ReleaseWriterLock(); }

private:
  CReaderWriterLock& mLock;
};

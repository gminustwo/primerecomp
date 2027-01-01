#pragma once

#include "Kyoto/Threads/CReaderWriterLock.hpp"

class CScopedReaderLock {
public:
  inline explicit CScopedReaderLock(CReaderWriterLock& lock) : mLock(lock) {
    mLock.AcquireReaderLock();
  }
  inline ~CScopedReaderLock() { mLock.ReleaseReaderLock(); }

private:
  CReaderWriterLock& mLock;
};

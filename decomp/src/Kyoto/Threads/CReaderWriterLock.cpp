#include "Kyoto/Threads/CReaderWriterLock.hpp"

CReaderWriterLock::CReaderWriterLock() : mLock() { nn::os::InitializeReaderWriterLock(&mLock); }

CReaderWriterLock::~CReaderWriterLock() { nn::os::FinalizeReaderWriterLock(&mLock); }

void CReaderWriterLock::AcquireReaderLock() { nn::os::AcquireReadLock(&mLock); }

void CReaderWriterLock::AcquireWriterLock() { nn::os::AcquireWriteLock(&mLock); }

bool CReaderWriterLock::TryAcquireReaderLock() { return nn::os::TryAcquireReadLock(&mLock); }

bool CReaderWriterLock::TryAcquireWriterLock() { return nn::os::TryAcquireWriteLock(&mLock); }

void CReaderWriterLock::ReleaseReaderLock() { nn::os::ReleaseReadLock(&mLock); }

void CReaderWriterLock::ReleaseWriterLock() { nn::os::ReleaseWriteLock(&mLock); }

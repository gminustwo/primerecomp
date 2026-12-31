#include "Kyoto/Threads/CSemaphore.hpp"

CSemaphore::CSemaphore(int count) : mSemaphore() {
  nn::os::InitializeSemaphore(&mSemaphore, count, 0x7fffffff);
}

CSemaphore::~CSemaphore() { nn::os::FinalizeSemaphore(&mSemaphore); }

void CSemaphore::Lock() { nn::os::AcquireSemaphore(&mSemaphore); }

void CSemaphore::Unlock() { nn::os::ReleaseSemaphore(&mSemaphore); }

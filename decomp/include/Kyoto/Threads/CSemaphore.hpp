#pragma once

#include "nn/os.hpp"
#include "types.h"

class CSemaphore {
public:
  CSemaphore(int count);
  ~CSemaphore();

  void Lock();
  void Unlock();

private:
  nn::os::SemaphoreType mSemaphore;
};
CHECK_SIZEOF(CSemaphore, 0x28);

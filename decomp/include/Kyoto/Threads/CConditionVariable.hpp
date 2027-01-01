#pragma once

#include "nn/os.hpp"
#include "types.h"

class CMutex;

class CConditionVariable {
public:
  CConditionVariable();
  ~CConditionVariable();

  void Wait(CMutex& mutex);
  void Signal();
  void Broadcast();

private:
  nn::os::ConditionVariableType mVariable;
};
CHECK_SIZEOF(CConditionVariable, 0x8);

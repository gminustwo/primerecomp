#pragma once

#include "nn/os.hpp"
#include "types.h"

// Around the system's own.
class CMutex {
public:
  enum ERecursive { kR_No, kR_Yes };

  CMutex(ERecursive recursive);
  ~CMutex();

  void Lock();
  void Unlock();

private:
  friend class CConditionVariable;

  nn::os::MutexType mMutex;
};
CHECK_SIZEOF(CMutex, 0x20);

// The same thing here.
class CLightMutex {
public:
  enum ERecursive { kR_No, kR_Yes };

  CLightMutex(ERecursive recursive = kR_Yes);
  ~CLightMutex();

  void Lock();
  void Unlock();

private:
  nn::os::MutexType mMutex;
};
CHECK_SIZEOF(CLightMutex, 0x20);

class CNonRecursiveMutex {
public:
  CNonRecursiveMutex();
  ~CNonRecursiveMutex();

  void Lock();
  void Unlock();

private:
  nn::os::MutexType mMutex;
};
CHECK_SIZEOF(CNonRecursiveMutex, 0x20);

// Waits without sleeping.
class CBusyMutex {
public:
  CBusyMutex();
  ~CBusyMutex();

  void Lock();
  void Unlock();

private:
  nn::os::BusyMutexType mMutex;
};
CHECK_SIZEOF(CBusyMutex, 0x18);

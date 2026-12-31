#pragma once

#include "Kyoto/Threads/CConditionVariable.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "types.h"

// Keeps the game's side from writing to the nodes' data while the scene reads it. The names of the values and fields are
// guesses.
class CSceneTransferLock {
public:
  // With the second, what was written is always read before more is.
  enum EPolicy { kP_Free, kP_Alternate };

  explicit CSceneTransferLock(EPolicy policy);
  ~CSceneTransferLock();

  void LockForPush();
  void UnlockFromPush();
  void LockForPull();
  void UnlockFromPull();

private:
  CMutex mMutex;
  CConditionVariable mPulled;
  bool mAlternate;
  bool mPushed;
};
CHECK_SIZEOF(CSceneTransferLock, 0x30);

class CScopedSceneTransferLock {
public:
  enum ELockType { kLT_Push, kLT_Pull };

  CScopedSceneTransferLock(CSceneTransferLock& lock, ELockType type);
  ~CScopedSceneTransferLock();

private:
  CSceneTransferLock& mLock;
  ELockType mType;
};
CHECK_SIZEOF(CScopedSceneTransferLock, 0x10);

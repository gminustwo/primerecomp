#include "Kyoto/Graphics/CSceneTransferLock.hpp"

CSceneTransferLock::CSceneTransferLock(EPolicy policy)
: mMutex(CMutex::kR_No), mAlternate(policy == kP_Alternate), mPushed(false) {}

CSceneTransferLock::~CSceneTransferLock() {}

void CSceneTransferLock::LockForPush() {
  mMutex.Lock();
  while (mAlternate && mPushed) {
    mPulled.Wait(mMutex);
  }
}

void CSceneTransferLock::UnlockFromPush() {
  mPushed = true;
  mMutex.Unlock();
}

void CSceneTransferLock::LockForPull() { mMutex.Lock(); }

void CSceneTransferLock::UnlockFromPull() {
  mPushed = false;
  mMutex.Unlock();
  mPulled.Broadcast();
}

CScopedSceneTransferLock::CScopedSceneTransferLock(CSceneTransferLock& lock, ELockType type)
: mLock(lock), mType(type) {
  if (type == kLT_Push) {
    mLock.LockForPush();
  } else {
    mLock.LockForPull();
  }
}

CScopedSceneTransferLock::~CScopedSceneTransferLock() {
  if (mType != kLT_Push) {
    mLock.UnlockFromPull();
  } else {
    mLock.UnlockFromPush();
  }
}

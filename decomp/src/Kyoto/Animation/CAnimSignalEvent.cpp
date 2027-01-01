#include "Kyoto/Animation/CAnimSignalEvent.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "rstl/new.hpp"

CAnimSignalEvent::CNode::CNode(const TFunction& function, void* data) : mFunction(function), mData(data), mNext(nullptr) {}

CAnimSignalEvent::CNode::~CNode() {
  if (mNext != nullptr) {
    delete mNext;
    mNext = nullptr;
  }
}

CAnimSignalEvent::CAnimSignalEvent() : mShared(nullptr) {}

CAnimSignalEvent::~CAnimSignalEvent() { Destroy(); }

void CAnimSignalEvent::Destroy() {
  mUser.reset();
  mScript.reset();
  if (mShared != nullptr) {
    delete mShared;
    mShared = nullptr;
  }
}

// The functions are all called the same way.
bool CAnimSignalEvent::AddUserSignal(const FAnimUserNotify& function, void* data) {
  CNode* const node = NEW CNode(reinterpret_cast< const CNode::TFunction& >(function), data);
  node->mNext = mUser.release();
  mUser.reset(node);
  return true;
}

bool CAnimSignalEvent::AddScriptSignal(const FAnimScriptNotify& function, void* data) {
  CNode* const node = NEW CNode(reinterpret_cast< const CNode::TFunction& >(function), data);
  node->mNext = mScript.release();
  mScript.reset(node);
  return true;
}

SSharedNotifyData* CAnimSignalEvent::AllocSharedData() {
  if (mShared != nullptr) {
    delete mShared;
  }
  mShared = NEW SSharedNotifyData();
  return mShared;
}

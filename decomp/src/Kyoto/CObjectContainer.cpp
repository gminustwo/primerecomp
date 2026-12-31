#include "Kyoto/CObjectContainer.hpp"

CObjectContainer::CObjectContainer(IObj* object)
: mObject(object), mLoadStatus(kLS_None), mLoadResult(kLR_None), mFailureCause(kOFC_None) {
  if (object != nullptr) {
    SetSuccess();
  }
}

void CObjectContainer::SetSuccess() {
  mLoadResult = kLR_Success;
  mFailureCause = kOFC_None;
  mLoadStatus = kLS_Done;
}

CObjectContainer::~CObjectContainer() {}

CObjectContainer::ELoadStatus CObjectContainer::SetLoadStatus(ELoadStatus status) {
  const short old = mLoadStatus;
  mLoadStatus = status;
  return ELoadStatus(old);
}

CObjectContainer::ELoadResult CObjectContainer::SetLoadResult(ELoadResult result) {
  const signed char old = mLoadResult;
  mLoadResult = result;
  return ELoadResult(old);
}

void CObjectContainer::SetFailure(EObjectFailureCause cause) {
  mLoadResult = kLR_Failure;
  mFailureCause = cause;
  mLoadStatus = kLS_Done;
}

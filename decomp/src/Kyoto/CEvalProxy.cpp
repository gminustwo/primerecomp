#include "Kyoto/CEvalProxy.hpp"

void CEvalProxyObj::Release(const CEvalProxyObj* obj) {
  if (obj != nullptr && --obj->mRefCount == 0) {
    delete obj;
  }
}

void CEvalProxyObj::__ProtectedReleaseByOwner(CEvalProxyObj* obj) {
  if (obj != nullptr) {
    obj->mOwner = nullptr;
    if (--obj->mRefCount == 0) {
      delete obj;
    }
  }
}

CEvalProxyRef::CEvalProxyRef(const CEvalProxyRef& other) : mObj(nullptr), mType(other.mType) {
  if (other.mObj != nullptr) {
    mObj = other.mObj;
    mObj->AddRef();
  }
}

CEvalProxyRef& CEvalProxyRef::operator=(const CEvalProxyRef& other) {
  if (this != &other) {
    if (mType == other.mType) {
      if (mObj != nullptr) {
        CEvalProxyObj::Release(mObj);
        mObj = nullptr;
      }
      if (other.mObj != nullptr) {
        mObj = other.mObj;
        mObj->AddRef();
      }
    } else {
      MismatchAssignmentError();
    }
  }
  return *this;
}

void CEvalProxyRef::MismatchAssignmentError() {
  if (mObj != nullptr) {
    CEvalProxyObj::Release(mObj);
    mObj = nullptr;
  }
}

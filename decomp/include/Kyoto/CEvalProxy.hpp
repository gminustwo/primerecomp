#pragma once

#include "types.h"

// What answers questions about something that may be gone. The names of the fields are guesses.
class CEvalProxyObj {
public:
  virtual ~CEvalProxyObj() {}

  static void Release(const CEvalProxyObj* obj);
  static void __ProtectedReleaseByOwner(CEvalProxyObj* obj);

  inline void AddRef() const { ++mRefCount; }

private:
  void* mOwner; // null when it is gone
  mutable int mRefCount;
};
CHECK_SIZEOF(CEvalProxyObj, 0x18);

class CEvalProxyRef {
public:
  enum EType : int { kT_Unknown0, kT_Lighting }; // the names are guesses

  inline explicit CEvalProxyRef(EType type) : mObj(nullptr), mType(type) {}
  CEvalProxyRef(const CEvalProxyRef& other);
  inline ~CEvalProxyRef() { CEvalProxyObj::Release(mObj); }
  // Only takes one of its own type; becomes empty else.
  CEvalProxyRef& operator=(const CEvalProxyRef& other);

  inline EType GetType() const { return mType; }

private:
  void MismatchAssignmentError();

  const CEvalProxyObj* mObj;
  EType mType;
};
CHECK_SIZEOF(CEvalProxyRef, 0x10);

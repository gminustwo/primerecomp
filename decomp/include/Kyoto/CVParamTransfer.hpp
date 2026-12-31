#pragma once

#include "Kyoto/CToken.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

// Something a factory is to know when it makes an object.
class IVParamObj : public IObj {};

template < typename T >
class TObjOwnerParam : public IVParamObj {
public:
  inline explicit TObjOwnerParam(T data) : mData(data) {}
  inline const T& GetData() const { return mData; }

private:
  T mData;
};

class CVParamTransfer {
public:
  inline CVParamTransfer() {}
  inline explicit CVParamTransfer(IVParamObj* object) : mObj(object) {}
  // Never moved: the game's lists copy it.
  inline CVParamTransfer(const CVParamTransfer& other) : mObj(other.mObj) {}
  inline CVParamTransfer& operator=(const CVParamTransfer& other) {
    mObj = other.mObj;
    return *this;
  }

private:
  rstl::rc_ptr< IVParamObj > mObj;
};
CHECK_SIZEOF(CVParamTransfer, 0x10);

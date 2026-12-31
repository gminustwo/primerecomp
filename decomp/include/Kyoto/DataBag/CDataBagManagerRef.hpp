#pragma once

#include "Kyoto/DataBag/CDataBagManager.hpp"
#include "rstl/shared_ptr.hpp"

// Keeps the manager of the data bags alive. There is one for all; the first one makes it, the last
// one deletes it.
class CDataBagManagerRef {
public:
  CDataBagManagerRef();
  ~CDataBagManagerRef();

  inline CDataBagManager* Get() const { return mManager.get(); }

private:
  static rstl::strong_ptr< CDataBagManager > AcquireRef();
  static rstl::strong_ptr< CDataBagManager > AcquireNewRef();

  rstl::strong_ptr< CDataBagManager > mManager;
};
CHECK_SIZEOF(CDataBagManagerRef, 0x10);

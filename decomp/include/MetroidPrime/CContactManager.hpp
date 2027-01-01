#pragma once

#include "MetroidPrime/CContactResult.hpp"
#include "rstl/TSignal.hpp"
#include "types.h"

class CStateManager;

// Asks whoever has connected what comes of a contact.
class CContactManager {
public:
  CContactManager();
  ~CContactManager();
  CContactResult ProcessContact(CStateManager& mgr, const CContactResult& a, const CContactResult& b);

  inline TSignalR< const CContactResult, CStateManager&, const CContactResult&, const CContactResult& >& ProcessContactSignal() {
    return mProcessContact;
  } // the name is a guess

private:
  TSignalR< const CContactResult, CStateManager&, const CContactResult&, const CContactResult& > mProcessContact;
};
CHECK_SIZEOF(CContactManager, 0x28);

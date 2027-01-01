#pragma once

#include "MetroidPrime/CIOWin.hpp"
#include "MetroidPrime/CStateManagerUnloader.hpp"
#include "types.h"

// Ends the state managers of the scenes between two worlds, while everything else goes on.
class CWorldTransitionUnloaderIOWin final : public CIOWin {
public:
  CWorldTransitionUnloaderIOWin(const TStateManagers& mgrs);
  ~CWorldTransitionUnloaderIOWin() override;

  EMessageResult OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue,
                           CIOWinUtils& utils) override;

private:
  CStateManagerUnloader mUnloader;
};
CHECK_SIZEOF(CWorldTransitionUnloaderIOWin, 0x98);

#pragma once

#include "MetroidPrime/NGameFlow.hpp"
#include "rstl/deque.hpp"
#include "types.h"

class CStateManager;

namespace NGameInstanceState {

// What is to be told to the whole game next.
class CGameFlowRequests {
public:
  CGameFlowRequests();

  void QueueGameFlowMessage(NGameFlow::EGameFlowMessages message);
  NGameFlow::EGameFlowMessages PopGameFlowMessage(const CStateManager& mgr);
  void QueueGameFlowEvent(const CStateManager& mgr, NGameFlow::EGameFlowEvents event);
  NGameFlow::EGameFlowEvents PopGameFlowEvent(const CStateManager& mgr);

private:
  rstl::deque< NGameFlow::EGameFlowMessages > mMessages;
  rstl::deque< NGameFlow::EGameFlowEvents > mEvents;
};
CHECK_SIZEOF(CGameFlowRequests, 0x40);

} // namespace NGameInstanceState

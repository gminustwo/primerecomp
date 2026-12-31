#pragma once

#include "MetroidPrime/NUIRelayGOC.hpp"
#include "rstl/deque.hpp"
#include "types.h"

class CStateManager;

namespace NGameInstanceState {

// What each of the state managers has still to hear from the others.
class CUIProxyRequests {
public:
  CUIProxyRequests();

  void QueueUIProxyEvent(const CStateManager& mgr, const NUIRelayGOC::SUIProxyEventData& data);
  uint GetStateManagerIndex(const CStateManager& mgr) const; // uint(-1) when it has none
  const NUIRelayGOC::SUIProxyEventData PopUIProxyEvent(const CStateManager& mgr);
  bool QueueIsEmpty(const CStateManager& mgr) const;

private:
  rstl::deque< NUIRelayGOC::SUIProxyEventData > mQueues[3];
};
CHECK_SIZEOF(CUIProxyRequests, 0x60);

} // namespace NGameInstanceState

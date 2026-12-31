#include "MetroidPrime/CGameFlowRequests.hpp"

namespace NGameInstanceState {

CGameFlowRequests::CGameFlowRequests() {}

void CGameFlowRequests::QueueGameFlowMessage(NGameFlow::EGameFlowMessages message) {
  mMessages.push_back(message);
}

NGameFlow::EGameFlowMessages CGameFlowRequests::PopGameFlowMessage(const CStateManager& mgr) {
  if (mMessages.empty()) {
    return NGameFlow::kGFM_None;
  }
  const NGameFlow::EGameFlowMessages message = mMessages.front();
  mMessages.pop_front();
  return message;
}

void CGameFlowRequests::QueueGameFlowEvent(const CStateManager& mgr, NGameFlow::EGameFlowEvents event) {
  mEvents.push_back(event);
}

NGameFlow::EGameFlowEvents CGameFlowRequests::PopGameFlowEvent(const CStateManager& mgr) {
  if (mEvents.empty()) {
    return NGameFlow::kGFE_None;
  }
  const NGameFlow::EGameFlowEvents event = mEvents.front();
  mEvents.pop_front();
  return event;
}

} // namespace NGameInstanceState

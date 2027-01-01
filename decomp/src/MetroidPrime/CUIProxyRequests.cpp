#include "MetroidPrime/CUIProxyRequests.hpp"

#include "MetroidPrime/CStateManager.hpp"

namespace NUIRelayGOC {

SUIProxyEventData::SUIProxyEventData(const SUIProxyEventData& other)
: mEvent(other.mEvent), mTransform(other.mTransform) {
  switch (mEvent) {
  case kUPE_ShowLabel:
  case kUPE_HideLabel:
    mLabel = SLdrLabelActionPayload::MakeCopy(other.mLabel);
    break;
  case kUPE_OpenTransition:
  case kUPE_SwapTransition:
    mTransition = SLdrTransitionActionPayload::MakeCopy(other.mTransition);
    break;
  case kUPE_QueueTutorial:
    mTutorial = SLdrTutorialActionPayload::MakeCopy(other.mTutorial);
    break;
  case kUPE_FilteredEvent:
    mFilter = SLdrDataEnumValueActionPayload::MakeCopy(other.mFilter);
    break;
  default:
    break;
  }
}

} // namespace NUIRelayGOC

namespace NGameInstanceState {

CUIProxyRequests::CUIProxyRequests() {}

void CUIProxyRequests::QueueUIProxyEvent(const CStateManager& mgr, const NUIRelayGOC::SUIProxyEventData& data) {
  const NStateManager::EStateManagerType type = mgr.GetType();
  if (type != NStateManager::kSMT_Game) {
    mQueues[0].push_back(NUIRelayGOC::SUIProxyEventData(data));
  }
  if (type != NStateManager::kSMT_Unknown2) {
    mQueues[1].push_back(NUIRelayGOC::SUIProxyEventData(data));
  }
  if (type != NStateManager::kSMT_Unknown0) {
    mQueues[2].push_back(NUIRelayGOC::SUIProxyEventData(data));
  }
}

uint CUIProxyRequests::GetStateManagerIndex(const CStateManager& mgr) const {
  switch (mgr.GetType()) {
  case NStateManager::kSMT_Game:
    return 0;
  case NStateManager::kSMT_Unknown2:
    return 1;
  case NStateManager::kSMT_Unknown0:
    return 2;
  default:
    return uint(-1);
  }
}

const NUIRelayGOC::SUIProxyEventData CUIProxyRequests::PopUIProxyEvent(const CStateManager& mgr) {
  rstl::deque< NUIRelayGOC::SUIProxyEventData >& queue = mQueues[GetStateManagerIndex(mgr)];
  if (!queue.empty()) {
    const NUIRelayGOC::SUIProxyEventData data = queue.front();
    queue.pop_front();
    return NUIRelayGOC::SUIProxyEventData(data);
  }
  static const NUIRelayGOC::SUIProxyEventData skNoEvent;
  return skNoEvent;
}

bool CUIProxyRequests::QueueIsEmpty(const CStateManager& mgr) const {
  const uint index = GetStateManagerIndex(mgr);
  return index == uint(-1) || mQueues[index].empty();
}

} // namespace NGameInstanceState

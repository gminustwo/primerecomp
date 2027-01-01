#include "MetroidPrime/CAITaskManager.hpp"

#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "rstl/algorithm.hpp"

static int sNextRequestId; // the name is a guess

namespace {
struct SEarlierFrame { // the name is a guess
  inline bool operator()(const CAITaskRequest& a, const CAITaskRequest& b) const {
    return a.GetFrame() < b.GetFrame();
  }
};
} // namespace

// Gives none back that belongs to a frame that is over.
static inline void DropExpired(CAITaskManager::TRequests& requests, const CStateManager& mgr) {
  CAITaskManager::TRequests::iterator it = requests.begin();
  while (it != requests.end() && it->GetFrame() < uint(mgr.GetFrameCount())) {
    it = requests.erase(it);
  }
}

static inline CAITaskManager::TRequests::iterator FindRequest(CAITaskManager::TRequests& requests, int id) {
  CAITaskManager::TRequests::iterator it = requests.begin();
  for (; it != requests.end(); ++it) {
    if (it->GetId() == id) {
      break;
    }
  }
  return it;
}

CAITaskRequest::CAITaskRequest(TUniqueId owner, EAITaskType type, uint frame, uint requestedIn)
: mId(sNextRequestId++), mType(type), mFrameRequestedIn(requestedIn), mFrame(frame), mOwner(owner) {}

bool CAITaskRequest::TryExecute(const CStateManager& mgr) const { return uint(mgr.GetFrameCount()) >= mFrame; }

bool CAITaskRequest::IsExpired(const CStateManager& mgr) const { return mFrame < uint(mgr.GetFrameCount()); }

CAITaskManager::CAITaskManager() {
  for (TRequests& requests : mRequests) {
    requests.reserve(skMostRequests);
  }
}

CAITaskRequest CAITaskManager::RequestImmediate(TUniqueId owner, CStateManager& mgr, EAITaskType type) {
  CleanupExpiredRequests(mgr);
  const uint frame = mgr.GetFrameCount();
  const CAITaskRequest request(owner, type, frame, frame);
  TRequests& requests = mRequests[type];
  if (requests.size() < requests.capacity()) {
    requests.insert_into(requests.begin(), 1, rstl::const_counting_iterator< CAITaskRequest >(&request, 0));
  }
  return request;
}

void CAITaskManager::CleanupExpiredRequests(const CStateManager& mgr) {
  for (TRequests& requests : mRequests) {
    DropExpired(requests, mgr);
  }
}

CAITaskRequest CAITaskManager::RequestTimeRange(TUniqueId owner, CStateManager& mgr, EAITaskType type, float shortest,
                                                float longest) {
  return RequestTimeRange(owner, mgr, type, shortest, longest, 1);
}

CAITaskRequest CAITaskManager::RequestTimeRange(TUniqueId owner, CStateManager& mgr, EAITaskType type, float shortest,
                                                float longest, uint interval) {
  CleanupExpiredRequests(mgr);
  uint now = mgr.GetFrameCount();
  if (interval == 0) {
    interval = 1;
  }
  if (interval > 1) {
    now += now % interval;
  }
  const float framesPerSecond = 1.f / CGameArchitectureSupport::GetSimulationTimeStep();
  const uint first = now + uint(framesPerSecond * shortest);
  TRequests& requests = mRequests[type];
  if (requests.size() >= requests.capacity()) {
    return CAITaskRequest(owner, type, first, now);
  }

  const uint last = now + uint(framesPerSecond * longest);
  uint best = first;
  uint fewest = uint(-1);
  TRequests::iterator it = requests.begin();
  TRequests::iterator bestPlace = it;
  for (uint frame = first; frame <= last; frame += interval) {
    uint count;
    it = GetNumScheduledTasks(frame, requests, it, count);
    if (count == 0) {
      best = frame;
      bestPlace = it;
      break;
    }
    if (count < fewest) {
      best = frame;
      fewest = count;
      bestPlace = it;
    }
  }
  const CAITaskRequest request(owner, type, best, now);
  requests.insert_into(bestPlace, 1, rstl::const_counting_iterator< CAITaskRequest >(&request, 0));
  return request;
}

CAITaskManager::TRequests::iterator CAITaskManager::GetNumScheduledTasks(uint frame, const TRequests& requests,
                                                                         TRequests::iterator from,
                                                                         uint& count) const {
  count = 0;
  for (; from != requests.end(); ++from) {
    if (from->GetFrame() == frame) {
      ++count;
    } else if (from->GetFrame() > frame) {
      break;
    }
  }
  return from;
}

void CAITaskManager::UpdateRequestToUseNextAvailableFrame(CStateManager& mgr, EAITaskType type,
                                                          CAITaskRequest& request) {
  const uint now = mgr.GetFrameCount();
  TRequests& requests = mRequests[type];
  uint inItsFrame;
  GetNumScheduledTasks(request.GetFrame(), requests, requests.begin(), inItsFrame);
  uint best = request.GetFrame();
  TRequests::iterator it = requests.begin();
  for (uint frame = now; frame < request.GetFrame(); ++frame) {
    uint count;
    it = GetNumScheduledTasks(frame, requests, it, count);
    if (count < inItsFrame) {
      best = frame;
      break;
    }
  }
  if (best < request.GetFrame()) {
    request.SetFrame(best);
    const TRequests::iterator found = FindRequest(requests, request.GetId());
    if (found != requests.end()) {
      found->SetFrame(best);
    }
    rstl::sort(requests.begin(), requests.end(), SEarlierFrame());
  }
}

void CAITaskManager::CancelRequest(const CAITaskRequest& request) {
  TRequests& requests = mRequests[request.GetType()];
  const TRequests::iterator it = FindRequest(requests, request.GetId());
  if (it != requests.end()) {
    requests.erase(it);
  }
}

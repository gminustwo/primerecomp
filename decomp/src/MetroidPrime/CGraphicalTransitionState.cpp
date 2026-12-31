#include "MetroidPrime/CGraphicalTransitionState.hpp"

#include "MetroidPrime/ScriptLoader/SLdrTransitionActionPayload.hpp"

namespace NGameInstanceState {

CGraphicalTransitionState::CGraphicalTransitionState() : mAvailable(false), mIsOpen(false), mPhase(kP_None) {}

void CGraphicalTransitionState::SetTransitionAvailable(bool available) {
  if (available) {
    mAvailable = true;
  } else {
    const CGraphicalTransitionState none; // the game copies it
    *this = none;
  }
}

float CGraphicalTransitionState::GetTransitionOnTime(const CDataEnumValue& transition) const {
  const float* const time = mOnTimes.find_sorted(transition);
  return time != nullptr ? *time : 0.f;
}

CGraphicalTransitionRequests::CGraphicalTransitionRequests()
: mCreateCinematicSkip(false), mDestroyCinematicSkip(false) {}

void CGraphicalTransitionRequests::OpenTransition(const CDataEnumValue& transition,
                                                  NGameFlow::EGameFlowMessages message) {
  SLdrTransitionActionPayload payload;
  payload.x8_ = transition;
  OpenTransition(payload, message);
}

void CGraphicalTransitionRequests::OpenTransition(const SLdrTransitionActionPayload& payload,
                                                  NGameFlow::EGameFlowMessages message) {
  for (const SRequest& request : mRequests) {
    if (request.mTransition == payload.x8_) {
      return;
    }
  }
  mRequests.push_back(SRequest(payload.x8_, kR_Open, message));
}

void CGraphicalTransitionRequests::CloseCurrentTransition(bool skip) {
  if (!mRequests.empty() && mRequests[0].mRequest == kR_Open) {
    mRequests[0].mRequest = kR_Close;
  }
  if (skip) {
    if (mCreateCinematicSkip) {
      mCreateCinematicSkip = false;
    } else {
      mDestroyCinematicSkip = true;
    }
  }
}

void CGraphicalTransitionRequests::SwapCurrentTransition(const CDataEnumValue& transition, bool close) {
  SLdrTransitionActionPayload payload;
  payload.x8_ = transition;
  SwapCurrentTransition(payload, close);
}

// Closes the current one when it is the same already.
void CGraphicalTransitionRequests::SwapCurrentTransition(const SLdrTransitionActionPayload& payload, bool close) {
  if (mRequests.size() == 1 && mRequests[0].mRequest == kR_Open) {
    if (payload.x8_ == mRequests[0].mTransition) {
      if (close) {
        mRequests[0].mRequest = kR_Close;
      }
    } else {
      mRequests[0].mRequest = kR_Swap;
      mRequests.push_back(SRequest(payload.x8_, close ? kR_Close : kR_Open, NGameFlow::kGFM_None));
    }
  }
}

void CGraphicalTransitionRequests::KillCurrentTransition() {
  if (!mRequests.empty()) {
    mRequests[0].mRequest = kR_Kill;
  }
}

void CGraphicalTransitionRequests::ClearCompletedTransitions() {
  for (TRequests::iterator it = mRequests.begin(); it != mRequests.end();) {
    if (it->mRequest != kR_Open) {
      it = mRequests.erase(it, it + 1);
    } else {
      ++it;
    }
  }
}

void CGraphicalTransitionRequests::ClearSwappedTransition() {
  if (mRequests.size() > 0 && mRequests[0].mRequest == kR_Swap) {
    mRequests.erase(mRequests.begin(), mRequests.begin() + 1);
  }
}

bool CGraphicalTransitionRequests::ConsumeCreateCinematicSkip(const CStateManager& mgr) {
  const bool create = mCreateCinematicSkip;
  mCreateCinematicSkip = false;
  return create;
}

bool CGraphicalTransitionRequests::ConsumeDestroyCinematicSkip(const CStateManager& mgr) {
  const bool destroy = mDestroyCinematicSkip;
  mDestroyCinematicSkip = false;
  return destroy;
}

CGraphicalTransitionRequests::TRequests& CGraphicalTransitionRequests::CommandQueue(const CStateManager& mgr) {
  return mRequests;
}

} // namespace NGameInstanceState

#include "MetroidPrime/CGameHint.hpp"

#include "rstl/algorithm.hpp"

CGameHint::CGameHint(TUniqueId id, int priority, uint frame)
: mHintId(id), mPriority(priority), mFrame(frame), mForceRemoval(false) {}

TUniqueId CGameHint::GetSenderId() const { return mSenders.empty() ? kInvalidUniqueId : mSenders[0]; }

void CGameHint::ClearSenders() { mSenders.clear(); }

void CGameHint::AddSender(TUniqueId sender) {
  if (rstl::find(mSenders.begin(), mSenders.end(), sender) == mSenders.end()) {
    mSenders.push_back(sender);
  }
}

void CGameHint::RemoveSender(TUniqueId sender, CStateManager&) {
  rstl::reserved_vector< TUniqueId, 8 >::iterator it =
      rstl::find(mSenders.begin(), mSenders.end(), sender);
  if (it == mSenders.end()) {
    it = mSenders.begin(); // from somebody who hadn't asked: it takes back the first one's
  }
  mSenders.erase(it, it + 1);
}

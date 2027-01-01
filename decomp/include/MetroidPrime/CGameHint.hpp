#pragma once

#include "MetroidPrime/InvalidIds.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CStateManager;

// A hint that was asked for, and who asked. It holds until all of them have taken it back.
class CGameHint {
public:
  CGameHint(TUniqueId id, int priority, uint frame);
  TUniqueId GetSenderId() const;
  void ClearSenders();
  void AddSender(TUniqueId sender);
  void RemoveSender(TUniqueId sender, CStateManager& mgr);

  // The game inlines these; the names are Prime 3's or guesses.
  inline TUniqueId GetHintId() const { return mHintId; }
  inline int GetPriority() const { return mPriority; }
  inline uint GetFrame() const { return mFrame; }
  inline void SetFrame(uint frame) { mFrame = frame; }
  inline int GetSenderCount() const { return mSenders.size(); }
  inline bool HasSenders() const { return !mSenders.empty(); }
  inline bool GetForceRemoval() const { return mForceRemoval; }
  inline void SetForceRemoval(bool remove) { mForceRemoval = remove; }

private:
  TUniqueId mHintId;
  int mPriority;
  uint mFrame; // guess: the hint manager's when it was last asked for
  rstl::reserved_vector< TUniqueId, 8 > mSenders;
  bool mForceRemoval;
};
CHECK_SIZEOF(CGameHint, 0x34);

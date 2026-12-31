#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/string.hpp"
#include "types.h"

namespace NGameInstanceState {

// What the game keeps for the ones that go with the player. Nothing in the game calls it.
class CBuddyState {
public:
  // The names of the fields are guesses.
  struct SBuddyState {
    inline SBuddyState() : x18_(0) {}

    rstl::string mName;
    ulong x18_;
  };

  SBuddyState& BuddyState(TUniqueId id); // makes one if there is none
  void RemoveBuddyState(TUniqueId id);

private:
  rstl::key_value_vector< TUniqueId, SBuddyState > mStates; // not in order
};
CHECK_SIZEOF(CBuddyState::SBuddyState, 0x20);
CHECK_SIZEOF(CBuddyState, 0x28);

} // namespace NGameInstanceState

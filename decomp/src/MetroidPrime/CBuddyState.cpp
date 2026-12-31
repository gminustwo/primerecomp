#include "MetroidPrime/CBuddyState.hpp"

#include "rstl/algorithm.hpp"

namespace NGameInstanceState {

CBuddyState::SBuddyState& CBuddyState::BuddyState(TUniqueId id) {
  if (rstl::find(mStates.keys().begin(), mStates.keys().end(), id) == mStates.keys().end()) {
    mStates.reserve(4);
    mStates.insert_unsorted(id, SBuddyState());
  }
  if (SBuddyState* const state = mStates.find_unsorted(id)) {
    return *state;
  }
  static SBuddyState sNone;
  return sNone;
}

void CBuddyState::RemoveBuddyState(TUniqueId id) {
  if (rstl::find(mStates.keys().begin(), mStates.keys().end(), id) != mStates.keys().end()) {
    mStates.remove_unsorted(id);
  }
}

} // namespace NGameInstanceState

template void rstl::key_value_vector< TUniqueId, NGameInstanceState::CBuddyState::SBuddyState >::remove_unsorted(
    const TUniqueId& key);

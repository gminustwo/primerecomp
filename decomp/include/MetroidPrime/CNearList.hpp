#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// Objects near something: up to 128.
class CNearList {
public:
  inline CNearList() {}
  inline void Add(const TUniqueId& id) { // the names of these are guesses
    if (mIds.size() < 128) {
      mIds.push_back(id);
    }
  }
  inline const rstl::reserved_vector< TUniqueId, 128 >& GetIds() const { return mIds; }
  inline rstl::reserved_vector< TUniqueId, 128 >& Ids() { return mIds; }
  // The last one takes its place.
  inline void Remove(rstl::reserved_vector< TUniqueId, 128 >::iterator at) {
    if (at != mIds.end()) {
      *at = mIds.back();
      mIds.pop_back();
    }
  }

private:
  rstl::reserved_vector< TUniqueId, 128 > mIds;
};

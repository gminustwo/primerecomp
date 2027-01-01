#pragma once

#include "types.h"

namespace NScriptData {

// The structures of the properties can't be copied with an assignment, only one by one.
template < typename From, typename To >
void VectorCopyHelper(const From& from, To& to) {
  to.clear();
  to.reserve(from.size());
  for (const auto& item : from) {
    to.push_back(item.MakeCopy(item));
  }
}

} // namespace NScriptData

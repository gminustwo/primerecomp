#pragma once

#include "types.h"

// One value of an enum: what a file calls it and what the code does. Tables are in the order of the ids.
struct SLdrEnumEntry {
  uint mId;
  int mValue;
};
CHECK_SIZEOF(SLdrEnumEntry, 8);

namespace NScriptLoader {

// Leaves the value alone when the table doesn't have the id.
bool LdrFindEnumEntry(int* value, uint id, const SLdrEnumEntry* entries, int count);

} // namespace NScriptLoader

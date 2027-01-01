#pragma once

#include "types.h"

namespace NResetObject {

// What an object is put back to its beginning for.
class SResetContext {
public:
  inline explicit SResetContext(int reason) : mReason(reason) {}

private:
  int mReason; // what the numbers stand for isn't known: 0 for those that come back
};
CHECK_SIZEOF(SResetContext, 4);

// How an object is teleported.
class STeleportOptions {
public:
  inline bool ShouldReset() const { return mReset; } // the name is a guess, as is the field's

private:
  bool mReset; // there may be more
};

} // namespace NResetObject

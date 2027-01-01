#pragma once

#include "types.h"

// The number of a bone or locator of a character, which is -1 where it has none of the name.
class CSegId {
public:
  inline CSegId() : mId(-1) {}
  inline explicit CSegId(int id) : mId(id) {}

  inline int GetId() const { return mId; }
  inline bool IsValid() const { return mId != -1; }
  inline bool operator==(const CSegId& other) const { return mId == other.mId; }
  inline bool operator!=(const CSegId& other) const { return mId != other.mId; }

private:
  int mId;
};
CHECK_SIZEOF(CSegId, 0x4);

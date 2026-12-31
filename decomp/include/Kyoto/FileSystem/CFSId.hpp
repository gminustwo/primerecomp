#pragma once

#include "types.h"

// Names one command or open file; 0 is none.
class CFSId {
public:
  explicit CFSId(bool generate);
  inline explicit CFSId(ulong value) : mValue(value) {}

  bool IsValid() const;
  bool operator==(const CFSId& other) const;
  bool operator!=(const CFSId& other) const;

  inline ulong GetValue() const { return mValue; }

private:
  static ulong sValueMRU;

  ulong mValue;
};
CHECK_SIZEOF(CFSId, 0x8);

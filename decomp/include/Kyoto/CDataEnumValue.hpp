#pragma once

#include "Kyoto/CObjectId.hpp"
#include "types.h"

class CInputStream;

// A value of an enum that lives in the game's data instead of its code.
class CDataEnumValue {
public:
  CDataEnumValue();
  CDataEnumValue(CInputStream& in);
  CDataEnumValue(uint id, CObjectId type);
  CDataEnumValue(uint id);

  static const CDataEnumValue& Invalid();
  uint GetId() const;
  bool IsValid() const;
  inline bool operator==(const CDataEnumValue& other) const { return mId == other.mId; }
  inline bool operator<(const CDataEnumValue& other) const { return mId < other.mId; }

private:
  uint mId;
};
CHECK_SIZEOF(CDataEnumValue, 4);

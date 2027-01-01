#pragma once

#include "Kyoto/CObjectId.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// An asset's type and name.
struct SResTag {
  SResTag() = default;
  SResTag(CInputStream& in);
  void PutTo(COutputStream& out) const;

  uint mType;
  CObjectId mId;
};
CHECK_SIZEOF(SResTag, 0x14);

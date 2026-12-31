#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/SGameAreaHeader.hpp"
#include "types.h"

// Which area something is about. The names of the fields are guesses.
struct SAreaInfoContext {
  SAreaInfoContext(const CObjectId& area, const CObjectId& parent, NGameArea::ERoomType type);

  CObjectId mArea;
  CObjectId mParent;
  NGameArea::ERoomType mRoomType;
};
CHECK_SIZEOF(SAreaInfoContext, 0x24);

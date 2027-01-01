#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProductionWorkStages.hpp"
#include "types.h"

class CInputStream;

namespace NGameArea {

// Areas are in each other: a room is in a zone. Only the names of the values are guesses, after what asks for them.
enum ERoomType : int {
  kRT_Room, // playable, as 7
  kRT_Zone, // has no parent area
  kRT_Unknown2,
  kRT_Ui3, // these three are the user interface's
  kRT_Ui4,
  kRT_Ui5,
  kRT_Unknown6,
  kRT_Room7,
  kRT_Unknown8,
  kRT_Max = 10
};

// What the start of an area's file says. The names of the fields are guesses.
struct SGameAreaHeader {
  SGameAreaHeader();
  explicit SGameAreaHeader(CInputStream& in);
  SGameAreaHeader(const SGameAreaHeader& other);
  SGameAreaHeader& operator=(const SGameAreaHeader& other);

  CObjectId mParentAssetId;
  ERoomType mRoomType;
  ushort x14_;
  bool mHasOcclusion;
  CObjectId mOcclusionId;
  CObjectId mBlendPaletteIds[3];
  CObjectId mLegacyPathfindingId;
  SLdrProductionWorkStages mWorkStages;
};
CHECK_SIZEOF(SGameAreaHeader, 0x80);
CHECK_OFFSETOF(SGameAreaHeader, mLegacyPathfindingId, 0x58);

} // namespace NGameArea

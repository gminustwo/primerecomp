#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "types.h"

// Objects made during the game, from others that the level's file has.
namespace NGeneration {

struct SGenerateOptions; // what a generator asks for

// Whether something is ready to be used again. The names are guesses.
enum EResetResult { kRR_Ready, kRR_NotSupported, kRR_SomeNotReady };
enum EGenerationMode { kGM_Unknown0, kGM_Pooled }; // names are guesses

// Who made an object. Those of one set have the same id, and only they can name each other by their editor ids. The names
// of the fields are guesses.
struct SGenerationInfo {
  inline SGenerationInfo() : mSetId(kInvalidEditorId), mGeneratorId(kInvalidUniqueId), x14_(0), mMode(kGM_Unknown0) {}

  CGuid mSetId;
  TUniqueId mGeneratorId; // none: it was in the level from the start
  ushort x14_;
  EGenerationMode mMode;
};
CHECK_SIZEOF(SGenerationInfo, 0x1c);

} // namespace NGeneration

#pragma once

#include "types.h"

namespace NModCon {
// The steps of getting ModCon ready for a picture, one after the other. The names of the values are guesses, from what
// a node does for each.
enum EDuty : int {
  kD_CheckVisibility,
  kD_PickLodLevels,
  kD_SetupInstancing,
  kD_BinData,
  kD_UpdateVisibleRefs,
  kD_RememberVisible,
  kD_Count
};

// How many jobs share it.
ushort get_job_count_for_duty(EDuty duty);
} // namespace NModCon

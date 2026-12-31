#pragma once

#include "Kyoto/Graphics/NDynamicResolution.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "types.h"

// What CPerformanceHintManager keeps in a list. The names are guesses.
struct SPerformanceHint {
  int mPriority = 10;
  NDynamicResolution::SDesc mDynamicResolution;
  rstl::intrusive_list_hook< SPerformanceHint, 0, true > mLink;
};
CHECK_SIZEOF(SPerformanceHint, 0x38);

#pragma once

#include "types.h"

// How many samples a pixel has. The values' names are guesses.
enum EMultiSample : int { kMS_1, kMS_2, kMS_4, kMS_8 };

namespace NMultiSample {

uint multisample_value_to_sample_count(EMultiSample value);
EMultiSample multisample_count_to_value(uint count);

} // namespace NMultiSample

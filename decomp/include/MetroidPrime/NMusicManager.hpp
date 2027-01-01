#pragma once

#include "types.h"

namespace NMusicManager {
// Whose beat: 0 is the music as a whole, then the tracks from 1 on. The names are guesses.
enum ERetronomeTrack { kRT_None = -1, kRT_Music };
// Which mix of the music plays. The names are guesses.
enum EMixState { kMS_Invalid = -1, kMS_Any, kMS_Current, kMS_First, kMS_Default = 5, kMS_Count = 36 };
// What a transition waits for. The names are guesses.
enum ESynchronization { kS_None, kS_Beat, kS_Measure };
// The names are guesses.
enum EMusicFadeTimeUnitType { kFTU_Seconds, kFTU_Beats, kFTU_Measures };
} // namespace NMusicManager

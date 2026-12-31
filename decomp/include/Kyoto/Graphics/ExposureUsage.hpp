#pragma once

// Which of the two exposures of the picture: the one set for the room, or the one that follows how
// bright the picture is. The names are guesses from the functions that work them out,
// NTonemap::get_static_inverse_exposure and get_auto_inverse_exposure.
enum EExposureUsage { kEU_Static, kEU_Auto };

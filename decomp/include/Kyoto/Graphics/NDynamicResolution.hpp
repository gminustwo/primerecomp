#pragma once

#include "types.h"

namespace NDynamicResolution {

// The names of the modes and of all fields are guesses.
enum EMode : signed char { kM_Off, kM_Monitor, kM_Explicit };

// The resolution is what the game says.
struct SExplicitModeDesc {
  SExplicitModeDesc();

  uchar mTransition;
  float mScale;
};
CHECK_SIZEOF(SExplicitModeDesc, 0x8);

// The resolution goes down as far as needed to keep the frame rate.
struct SMonitorModeDesc {
  SMonitorModeDesc();

  float x0_;
  float mScale; // to start from
  float x8_;
  float xc_;
  float x10_;
};
CHECK_SIZEOF(SMonitorModeDesc, 0x14);

struct SDesc {
  SDesc();

  EMode mMode;
  SExplicitModeDesc mExplicit;
  SMonitorModeDesc mMonitor;
  bool x20_;
};
CHECK_SIZEOF(SDesc, 0x24);

} // namespace NDynamicResolution

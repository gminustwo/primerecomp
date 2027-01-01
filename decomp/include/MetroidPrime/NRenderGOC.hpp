#pragma once

#include "types.h"

namespace NRenderGOC {
// Where something is drawn. The names of the values are guesses.
enum ERenderTargetScene {
  kRTS_World,        // the scene of its area
  kRTS_Orthographic, // the user interface's two, in games that have one
  kRTS_Perspective,
};
} // namespace NRenderGOC

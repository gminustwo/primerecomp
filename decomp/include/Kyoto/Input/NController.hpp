#pragma once

#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "types.h"

namespace NController {

// How one of a controller's motors is to move. The names of the fields are guesses.
struct SLRAState {
  float mLowAmplitude;
  float mLowFrequency;
  float mHighAmplitude;
  float mHighFrequency;
};
CHECK_SIZEOF(SLRAState, 0x10);

// Nothing in the middle and near the edge, and the sticks' angles near an axis become the axis. The names are guesses.
CVector2f ApplyDeadZoneToStick(CVector2f stick, float inner, float outer, float edge, CAbsAngle deadAngle, CRelAngle turn);

} // namespace NController

#pragma once

#include "Kyoto/Math/CVector3f.hpp"

namespace NForceField {
// The plane the force stays in. The names are guesses, from the axis that is left out.
enum ERadialForceConstraintPlane { kRFP_None, kRFP_XZ, kRFP_XY, kRFP_YZ };

// The direction in that plane, or one of the axes when there is none.
CVector3f calculate_constrained_direction(ERadialForceConstraintPlane plane, const CVector3f& direction);
} // namespace NForceField

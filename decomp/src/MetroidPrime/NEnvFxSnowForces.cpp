#include "MetroidPrime/CEnvFxManagerGrid.hpp"

namespace NEnvFxSnowForces {

// An asset in the GameCube game, part of the program here. It isn't copied: a build has to take the numbers from the
// player's own game.
extern const float skForces[256][2];

const float* get_forces_data() { return skForces[0]; }

int get_forces_count() { return 256; }

} // namespace NEnvFxSnowForces

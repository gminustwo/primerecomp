#pragma once

#include "types.h"

class CObjectId;

namespace NParticle {
// The same effect started at the same time by the same one always looks the same.
uint generate_random_seed_for_child_system(uint seed, const CObjectId& child, int time, int index);
} // namespace NParticle

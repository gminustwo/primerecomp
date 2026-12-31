#include "Kyoto/Particles/NParticleUtils.hpp"

#include "Kyoto/CObjectId.hpp"

// FNV-1a, by whole numbers instead of bytes.
uint NParticle::generate_random_seed_for_child_system(uint seed, const CObjectId& child, int time, int index) {
  const uint prime = 0x1000193;
  uint hash = (seed ^ 0x811c9dc5) * prime;
  hash = (hash ^ child.GetHashValue()) * prime;
  hash = (hash ^ uint(time)) * prime;
  return (hash ^ uint(index)) * prime;
}

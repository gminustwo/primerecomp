#pragma once

#include "Kyoto/Particles/CParticleGen.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"

// Keeps effects whose owner is gone until they have run out.
class CDyingParticleManager {
public:
  CDyingParticleManager();
  ~CDyingParticleManager();

  void UpdateParticles(float dt, NParticle::TUpdateFlags flags);
  void Clear();
  void TakeOwnership(rstl::single_ptr< CParticleGen >& gen);

private:
  rstl::vector< rstl::single_ptr< CParticleGen > > mParticles; // the name is a guess
};
CHECK_SIZEOF(CDyingParticleManager, 0x10);

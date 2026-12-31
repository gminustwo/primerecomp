#pragma once

#include "Kyoto/Particles/CParticleGen.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CChar;
class CStateManager;

// The effects of creatures that are already gone. The names of the fields are guesses.
class CEffectsManager {
public:
  CEffectsManager();
  ~CEffectsManager();

  bool AddCharacter(const rstl::ncrc_ptr< CChar >& character); // false: it has no effects that go on
  void RemoveCharacter(const rstl::ncrc_ptr< CChar >& character);
  void Update(double dt, CStateManager& mgr);
  void Clear();

private:
  bool InternalAddCharacter(const rstl::ncrc_ptr< CChar >& character);

  rstl::vector< rstl::ncrc_ptr< CChar > > mCharacters;
  rstl::vector< rstl::single_ptr< CParticleGen > > mEffects;
};
CHECK_SIZEOF(CEffectsManager, 0x20);

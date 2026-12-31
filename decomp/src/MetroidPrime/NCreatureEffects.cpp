#include "MetroidPrime/NCreatureEffects.hpp"

#include "Kyoto/Animation/CChar.hpp"

// The game inlines it; the name is a guess.
static inline int FindEffect(int& effect, const rstl::string& name, const CChar& character) {
  if (effect == -2) {
    const rstl::optional_object< int > found = character.GetEffectId(name);
    effect = found.valid() ? *found : -1;
  }
  return effect;
}

bool NCreature::IsValidEffectID(int effect) { return effect >= 0; }

bool NCreature::StartEffect(int& effect, const rstl::string& name, CChar& character, bool oneShot,
                            const rstl::strong_ptr< CCoords >* coords) {
  const int id = FindEffect(effect, name, character);
  if (id == -1) {
    return false;
  }
  return oneShot ? character.PlayOneShotEffect(id, false, coords, nullptr)
                 : character.SetLoopingEffectState(id, true, false, coords);
}

void NCreature::StopEffect(int& effect, const rstl::string& name, CChar& character) {
  const int id = FindEffect(effect, name, character);
  if (id != -1) {
    character.SetLoopingEffectState(id, false, false, nullptr);
  }
}

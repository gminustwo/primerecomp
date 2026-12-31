#pragma once

#include "rstl/string.hpp"

class CCoords;
class CChar;

namespace rstl {
template < typename T >
class strong_ptr;
}

namespace NCreature {
// Whether the character gave the effect a number.
bool IsValidEffectID(int effect);
// effect is the number the character gave it, -2 as long as nobody has asked. The names are guesses.
bool StartEffect(int& effect, const rstl::string& name, CChar& character, bool oneShot,
                 const rstl::strong_ptr< CCoords >* coords);
void StopEffect(int& effect, const rstl::string& name, CChar& character);
} // namespace NCreature

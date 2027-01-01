#include "MetroidPrime/CDamageResult.hpp"

// Meant to have kInvalidUniqueId, but in the game that one gets its value only later while the program starts (its file comes
// after this one), so the id is 0 here.
const CDamageResult CDamageResult::skNone = {TUniqueId(0u), kR_None, 0.f};

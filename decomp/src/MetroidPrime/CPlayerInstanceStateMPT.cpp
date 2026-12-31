#include "MetroidPrime/CPlayerInstanceStateMPT.hpp"

const CFourCC CPlayerInstanceStateMPT::skGameId('M', 'P', 'R', 'T');

CFourCC CPlayerInstanceStateMPT::GetGameId() const { return skGameId; }

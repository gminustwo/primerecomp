#pragma once

#include "MetroidPrime/IAreaGameLogic.hpp"

// For a level that none of the games has anything of its own for.
class CAreaGameLogicDefault : public IAreaGameLogic {
public:
  static const uint skGameLogicType;

  CAreaGameLogicDefault(CGameArea& area);
};

#pragma once

#include "MetroidPrime/CActorMP1.hpp"
#include "types.h"

// Nothing makes one: only what the type list needs of it is in the game. The size is a guess from the GameCube game.
class CScriptDebugCameraWaypointMP1 : public CActorMP1 {
public:
  void* TypesMatch(int type) const override;

private:
  uint mValue;
};

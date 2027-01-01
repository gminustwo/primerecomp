#pragma once

#include "Kyoto/CFourCC.hpp"
#include "types.h"

// What the game adds to a scene.
class ISceneGameData {
public:
  virtual ~ISceneGameData() {}
  virtual bool GetGameTypesMatch(CFourCC id) const = 0; // whether it is that game's, or built on it
};
CHECK_SIZEOF(ISceneGameData, 0x8);

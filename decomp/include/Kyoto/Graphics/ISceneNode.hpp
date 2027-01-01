#pragma once

#include "types.h"

// Something in a scene, on the graphics thread's side.
class ISceneNode {
public:
  // The names of the values are guesses, except that there are builders and lists for each.
  enum EType { kT_Invalid = -1, kT_Render, kT_Camera, kT_Light, kT_Context };

  virtual ~ISceneNode() = 0;
};
CHECK_SIZEOF(ISceneNode, 0x8);

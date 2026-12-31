#pragma once

#include "types.h"

// What a node gets with a request to draw itself in some way of its own.
class IRenderSceneNodeCustomData {
public:
  virtual ~IRenderSceneNodeCustomData();
  virtual int GetId() const = 0; // which of the node's ways it is
  virtual bool IsInstancing() const { return false; }
};
CHECK_SIZEOF(IRenderSceneNodeCustomData, 0x8);

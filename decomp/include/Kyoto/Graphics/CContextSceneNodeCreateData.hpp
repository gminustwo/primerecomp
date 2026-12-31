#pragma once

#include "types.h"

// What a scene node that changes how the scene around it is drawn is made from.
class CContextSceneNodeCreateData {
public:
  CContextSceneNodeCreateData(const char* name);
  virtual ~CContextSceneNodeCreateData();
};
CHECK_SIZEOF(CContextSceneNodeCreateData, 0x8);

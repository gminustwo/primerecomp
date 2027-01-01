#pragma once

#include "types.h"

class CInputStream;
class CScriptLoadContext;

// What a level's file says about one component of a game object. Each kind of component has its own structure.
struct SGOComponentProperties {
  virtual ~SGOComponentProperties();
  virtual void Load(CInputStream& in, CScriptLoadContext& context) = 0;
};
CHECK_SIZEOF(SGOComponentProperties, 8);

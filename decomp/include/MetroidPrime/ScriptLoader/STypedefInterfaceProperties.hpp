#pragma once

#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CInputStream;
class CScriptLoadContext;

// The number a structure has in the game's files. Retro's editor made them up; they aren't checksums of the names.
enum ETypedefInterfaceType : uint {};

// A property that can be one of several structures, such as any kind of shape. The file says which one it is.
struct STypedefInterfaceProperties {
  virtual ~STypedefInterfaceProperties() {}
  virtual ETypedefInterfaceType GetTypedefInterfaceType() const = 0;
  virtual void Load(CInputStream& in, CScriptLoadContext& context) = 0;
  virtual rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const = 0;
};
CHECK_SIZEOF(STypedefInterfaceProperties, 8);

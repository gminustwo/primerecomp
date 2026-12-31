#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/rc_ptr.hpp"

class IGameSurface;

struct SLdrIGameSurface : STypedefInterfaceProperties {
  virtual rstl::auto_ptr< IGameSurface > BuildTypedefInterface(const rstl::rc_ptr< SLdrIGameSurface >& self) const = 0;
};

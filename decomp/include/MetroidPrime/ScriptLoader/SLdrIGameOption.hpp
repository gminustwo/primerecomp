#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/rc_ptr.hpp"

class IGameOption;

struct SLdrIGameOption : STypedefInterfaceProperties {
  virtual rstl::auto_ptr< IGameOption > BuildTypedefInterface(const rstl::rc_ptr< SLdrIGameOption >& self) const = 0;
};

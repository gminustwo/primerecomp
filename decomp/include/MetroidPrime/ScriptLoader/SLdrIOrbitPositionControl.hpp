#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/rc_ptr.hpp"

class IOrbitPositionControl;

struct SLdrIOrbitPositionControl : STypedefInterfaceProperties {
  virtual rstl::auto_ptr< IOrbitPositionControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIOrbitPositionControl >& self) const = 0;
};

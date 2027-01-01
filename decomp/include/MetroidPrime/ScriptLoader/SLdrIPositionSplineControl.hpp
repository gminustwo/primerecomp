#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/rc_ptr.hpp"

class IPositionSplineControl;

struct SLdrIPositionSplineControl : STypedefInterfaceProperties {
  virtual rstl::auto_ptr< IPositionSplineControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPositionSplineControl >& self) const = 0;
};

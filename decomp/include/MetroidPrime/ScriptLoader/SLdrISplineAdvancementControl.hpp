#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/rc_ptr.hpp"

class ISplineAdvancementControl;

struct SLdrISplineAdvancementControl : STypedefInterfaceProperties {
  virtual rstl::auto_ptr< ISplineAdvancementControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrISplineAdvancementControl >& self) const = 0;
};

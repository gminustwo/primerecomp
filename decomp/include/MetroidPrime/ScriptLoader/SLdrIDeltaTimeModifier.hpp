#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/rc_ptr.hpp"

class IDeltaTimeModifier;

struct SLdrIDeltaTimeModifier : STypedefInterfaceProperties {
  virtual rstl::auto_ptr< IDeltaTimeModifier > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDeltaTimeModifier >& self) const = 0;
};

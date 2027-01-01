#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/rc_ptr.hpp"

class ITargetSelector;

struct SLdrITargetSelector : STypedefInterfaceProperties {
  virtual rstl::auto_ptr< ITargetSelector > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetSelector >& self) const = 0;
};

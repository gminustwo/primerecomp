#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/rc_ptr.hpp"

class ITagCondition;

struct SLdrITagCondition : STypedefInterfaceProperties {
  virtual rstl::auto_ptr< ITagCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrITagCondition >& self) const = 0;
};

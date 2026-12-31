#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrIPhysicsPrimitive.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/rc_ptr.hpp"

class IDynamicPhysicsPrimitive;

struct SLdrIDynamicPhysicsPrimitive : SLdrIPhysicsPrimitive {
  using SLdrIPhysicsPrimitive::BuildTypedefInterface;
  virtual rstl::auto_ptr< IDynamicPhysicsPrimitive > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDynamicPhysicsPrimitive >& self) const = 0;
};

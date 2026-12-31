#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrIPhysicsPrimitive.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/rc_ptr.hpp"

class IActorPhysicsPrimitive;

struct SLdrIActorPhysicsPrimitive : SLdrIPhysicsPrimitive {
  using SLdrIPhysicsPrimitive::BuildTypedefInterface;
  virtual rstl::auto_ptr< IActorPhysicsPrimitive > BuildTypedefInterface(const rstl::rc_ptr< SLdrIActorPhysicsPrimitive >& self) const = 0;
};

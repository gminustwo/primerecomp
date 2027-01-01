#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/rc_ptr.hpp"

class ICreaturePositionLogic;

struct SLdrICreaturePositionLogic : STypedefInterfaceProperties {
  virtual rstl::auto_ptr< ICreaturePositionLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreaturePositionLogic >& self) const = 0;
};

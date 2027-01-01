#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/rc_ptr.hpp"

class ICreatureNavigationLogic;

struct SLdrICreatureNavigationLogic : STypedefInterfaceProperties {
  virtual rstl::auto_ptr< ICreatureNavigationLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureNavigationLogic >& self) const = 0;
};

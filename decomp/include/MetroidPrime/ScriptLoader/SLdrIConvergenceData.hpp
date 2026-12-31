#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/rc_ptr.hpp"

class IConvergenceData;

struct SLdrIConvergenceData : STypedefInterfaceProperties {
  virtual rstl::auto_ptr< IConvergenceData > BuildTypedefInterface(const rstl::rc_ptr< SLdrIConvergenceData >& self) const = 0;
};

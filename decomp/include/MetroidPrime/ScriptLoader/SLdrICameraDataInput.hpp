#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/rc_ptr.hpp"

class ICameraDataInput;

struct SLdrICameraDataInput : STypedefInterfaceProperties {
  virtual rstl::auto_ptr< ICameraDataInput > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraDataInput >& self) const = 0;
};

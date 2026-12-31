#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/rc_ptr.hpp"

class ITriggerDetectionStates;

struct SLdrITriggerDetectionStates : STypedefInterfaceProperties {
  virtual rstl::auto_ptr< ITriggerDetectionStates > BuildTypedefInterface(const rstl::rc_ptr< SLdrITriggerDetectionStates >& self) const = 0;
};

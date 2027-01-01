#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/rc_ptr.hpp"

class IVolumetricFogInterpolation;

struct SLdrIVolumetricFogInterpolation : STypedefInterfaceProperties {
  virtual rstl::auto_ptr< IVolumetricFogInterpolation > BuildTypedefInterface(const rstl::rc_ptr< SLdrIVolumetricFogInterpolation >& self) const = 0;
};

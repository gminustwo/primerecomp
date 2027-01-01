#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrICreatureAction.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/rc_ptr.hpp"

class ICreatureActionPattern;

struct SLdrICreatureActionPattern : SLdrICreatureAction {
  using SLdrICreatureAction::BuildTypedefInterface;
  virtual rstl::auto_ptr< ICreatureActionPattern > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureActionPattern >& self) const = 0;
};

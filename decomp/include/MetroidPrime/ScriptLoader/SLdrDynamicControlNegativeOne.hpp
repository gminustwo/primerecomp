#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicControl.hpp"

class CDynamicControlNegativeOne;

struct SLdrDynamicControlNegativeOne final : SLdrIDynamicControl {
  SLdrDynamicControlNegativeOne();
  SLdrDynamicControlNegativeOne(SLdrDynamicControlNegativeOne&& other) = default;
  ~SLdrDynamicControlNegativeOne() override;
  SLdrDynamicControlNegativeOne& operator=(SLdrDynamicControlNegativeOne&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDynamicControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDynamicControl >& self) const override;
  rstl::auto_ptr< CDynamicControlNegativeOne > BuildTypedef(const rstl::rc_ptr< SLdrDynamicControlNegativeOne >& self) const;

  static void Load(SLdrDynamicControlNegativeOne& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicControlNegativeOne& from, SLdrDynamicControlNegativeOne& to);
  static SLdrDynamicControlNegativeOne MakeCopy(const SLdrDynamicControlNegativeOne& from);
};
CHECK_SIZEOF(SLdrDynamicControlNegativeOne, 0x8);

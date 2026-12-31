#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicControl.hpp"

class CDynamicControlOne;

struct SLdrDynamicControlOne final : SLdrIDynamicControl {
  SLdrDynamicControlOne();
  SLdrDynamicControlOne(SLdrDynamicControlOne&& other) = default;
  ~SLdrDynamicControlOne() override;
  SLdrDynamicControlOne& operator=(SLdrDynamicControlOne&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDynamicControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDynamicControl >& self) const override;
  rstl::auto_ptr< CDynamicControlOne > BuildTypedef(const rstl::rc_ptr< SLdrDynamicControlOne >& self) const;

  static void Load(SLdrDynamicControlOne& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicControlOne& from, SLdrDynamicControlOne& to);
  static SLdrDynamicControlOne MakeCopy(const SLdrDynamicControlOne& from);
};
CHECK_SIZEOF(SLdrDynamicControlOne, 0x8);

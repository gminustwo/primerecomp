#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicControl.hpp"

class CDynamicControlNegate;

struct SLdrDynamicControlNegate final : SLdrIDynamicControl {
  rstl::rc_ptr< STypedefInterfaceProperties > mControl;

  SLdrDynamicControlNegate();
  SLdrDynamicControlNegate(SLdrDynamicControlNegate&& other) = default;
  ~SLdrDynamicControlNegate() override;
  SLdrDynamicControlNegate& operator=(SLdrDynamicControlNegate&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDynamicControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDynamicControl >& self) const override;
  rstl::auto_ptr< CDynamicControlNegate > BuildTypedef(const rstl::rc_ptr< SLdrDynamicControlNegate >& self) const;

  static void Load(SLdrDynamicControlNegate& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicControlNegate& from, SLdrDynamicControlNegate& to);
  static SLdrDynamicControlNegate MakeCopy(const SLdrDynamicControlNegate& from);
};
CHECK_SIZEOF(SLdrDynamicControlNegate, 0x18);

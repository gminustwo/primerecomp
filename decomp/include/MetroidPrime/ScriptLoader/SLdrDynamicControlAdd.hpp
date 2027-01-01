#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicControl.hpp"

class CDynamicControlAdd;

struct SLdrDynamicControlAdd final : SLdrIDynamicControl {
  rstl::rc_ptr< STypedefInterfaceProperties > mFirst;
  rstl::rc_ptr< STypedefInterfaceProperties > mSecond;

  SLdrDynamicControlAdd();
  SLdrDynamicControlAdd(SLdrDynamicControlAdd&& other) = default;
  ~SLdrDynamicControlAdd() override;
  SLdrDynamicControlAdd& operator=(SLdrDynamicControlAdd&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDynamicControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDynamicControl >& self) const override;
  rstl::auto_ptr< CDynamicControlAdd > BuildTypedef(const rstl::rc_ptr< SLdrDynamicControlAdd >& self) const;

  static void Load(SLdrDynamicControlAdd& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicControlAdd& from, SLdrDynamicControlAdd& to);
  static SLdrDynamicControlAdd MakeCopy(const SLdrDynamicControlAdd& from);
};
CHECK_SIZEOF(SLdrDynamicControlAdd, 0x28);

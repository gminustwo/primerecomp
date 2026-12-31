#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicControl.hpp"

class CDynamicControlMultiply;

struct SLdrDynamicControlMultiply final : SLdrIDynamicControl {
  rstl::rc_ptr< STypedefInterfaceProperties > mFirst;
  rstl::rc_ptr< STypedefInterfaceProperties > mSecond;

  SLdrDynamicControlMultiply();
  SLdrDynamicControlMultiply(SLdrDynamicControlMultiply&& other) = default;
  ~SLdrDynamicControlMultiply() override;
  SLdrDynamicControlMultiply& operator=(SLdrDynamicControlMultiply&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDynamicControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDynamicControl >& self) const override;
  rstl::auto_ptr< CDynamicControlMultiply > BuildTypedef(const rstl::rc_ptr< SLdrDynamicControlMultiply >& self) const;

  static void Load(SLdrDynamicControlMultiply& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicControlMultiply& from, SLdrDynamicControlMultiply& to);
  static SLdrDynamicControlMultiply MakeCopy(const SLdrDynamicControlMultiply& from);
};
CHECK_SIZEOF(SLdrDynamicControlMultiply, 0x28);

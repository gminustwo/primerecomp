#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicControl.hpp"

class CDynamicControlAnd;

struct SLdrDynamicControlAnd final : SLdrIDynamicControl {
  rstl::rc_ptr< STypedefInterfaceProperties > mFirst;
  rstl::rc_ptr< STypedefInterfaceProperties > mSecond;

  SLdrDynamicControlAnd();
  SLdrDynamicControlAnd(SLdrDynamicControlAnd&& other) = default;
  ~SLdrDynamicControlAnd() override;
  SLdrDynamicControlAnd& operator=(SLdrDynamicControlAnd&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDynamicControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDynamicControl >& self) const override;
  rstl::auto_ptr< CDynamicControlAnd > BuildTypedef(const rstl::rc_ptr< SLdrDynamicControlAnd >& self) const;

  static void Load(SLdrDynamicControlAnd& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicControlAnd& from, SLdrDynamicControlAnd& to);
  static SLdrDynamicControlAnd MakeCopy(const SLdrDynamicControlAnd& from);
};
CHECK_SIZEOF(SLdrDynamicControlAnd, 0x28);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicControl.hpp"

class CDynamicControlScriptedReal;

struct SLdrDynamicControlScriptedReal final : SLdrIDynamicControl {
  CDataEnumValue mScriptedReal;

  SLdrDynamicControlScriptedReal();
  SLdrDynamicControlScriptedReal(SLdrDynamicControlScriptedReal&& other) = default;
  ~SLdrDynamicControlScriptedReal() override;
  SLdrDynamicControlScriptedReal& operator=(SLdrDynamicControlScriptedReal&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDynamicControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDynamicControl >& self) const override;
  rstl::auto_ptr< CDynamicControlScriptedReal > BuildTypedef(const rstl::rc_ptr< SLdrDynamicControlScriptedReal >& self) const;

  static void Load(SLdrDynamicControlScriptedReal& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicControlScriptedReal& from, SLdrDynamicControlScriptedReal& to);
  static SLdrDynamicControlScriptedReal MakeCopy(const SLdrDynamicControlScriptedReal& from);
};
CHECK_SIZEOF(SLdrDynamicControlScriptedReal, 0x10);

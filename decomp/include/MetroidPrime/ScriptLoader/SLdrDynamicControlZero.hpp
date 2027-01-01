#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicControl.hpp"

class CDynamicControlZero;

struct SLdrDynamicControlZero final : SLdrIDynamicControl {
  SLdrDynamicControlZero();
  SLdrDynamicControlZero(SLdrDynamicControlZero&& other) = default;
  ~SLdrDynamicControlZero() override;
  SLdrDynamicControlZero& operator=(SLdrDynamicControlZero&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDynamicControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDynamicControl >& self) const override;
  rstl::auto_ptr< CDynamicControlZero > BuildTypedef(const rstl::rc_ptr< SLdrDynamicControlZero >& self) const;

  static void Load(SLdrDynamicControlZero& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicControlZero& from, SLdrDynamicControlZero& to);
  static SLdrDynamicControlZero MakeCopy(const SLdrDynamicControlZero& from);
};
CHECK_SIZEOF(SLdrDynamicControlZero, 0x8);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicControl.hpp"

class CDynamicControlOr;

struct SLdrDynamicControlOr final : SLdrIDynamicControl {
  rstl::rc_ptr< STypedefInterfaceProperties > mFirst;
  rstl::rc_ptr< STypedefInterfaceProperties > mSecond;

  SLdrDynamicControlOr();
  SLdrDynamicControlOr(SLdrDynamicControlOr&& other) = default;
  ~SLdrDynamicControlOr() override;
  SLdrDynamicControlOr& operator=(SLdrDynamicControlOr&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDynamicControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDynamicControl >& self) const override;
  rstl::auto_ptr< CDynamicControlOr > BuildTypedef(const rstl::rc_ptr< SLdrDynamicControlOr >& self) const;

  static void Load(SLdrDynamicControlOr& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicControlOr& from, SLdrDynamicControlOr& to);
  static SLdrDynamicControlOr MakeCopy(const SLdrDynamicControlOr& from);
};
CHECK_SIZEOF(SLdrDynamicControlOr, 0x28);

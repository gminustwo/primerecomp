#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicControl.hpp"

class CDynamicControlNot;

struct SLdrDynamicControlNot final : SLdrIDynamicControl {
  rstl::rc_ptr< STypedefInterfaceProperties > mControl;

  SLdrDynamicControlNot();
  SLdrDynamicControlNot(SLdrDynamicControlNot&& other) = default;
  ~SLdrDynamicControlNot() override;
  SLdrDynamicControlNot& operator=(SLdrDynamicControlNot&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDynamicControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDynamicControl >& self) const override;
  rstl::auto_ptr< CDynamicControlNot > BuildTypedef(const rstl::rc_ptr< SLdrDynamicControlNot >& self) const;

  static void Load(SLdrDynamicControlNot& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicControlNot& from, SLdrDynamicControlNot& to);
  static SLdrDynamicControlNot MakeCopy(const SLdrDynamicControlNot& from);
};
CHECK_SIZEOF(SLdrDynamicControlNot, 0x18);

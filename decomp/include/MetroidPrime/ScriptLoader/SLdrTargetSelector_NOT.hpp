#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetSelector.hpp"

class CTargetSelector_NOT;

struct SLdrTargetSelector_NOT final : SLdrITargetSelector {
  rstl::rc_ptr< STypedefInterfaceProperties > mSelector;

  SLdrTargetSelector_NOT();
  SLdrTargetSelector_NOT(SLdrTargetSelector_NOT&& other) = default;
  ~SLdrTargetSelector_NOT() override;
  SLdrTargetSelector_NOT& operator=(SLdrTargetSelector_NOT&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetSelector > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetSelector >& self) const override;
  rstl::auto_ptr< CTargetSelector_NOT > BuildTypedef(const rstl::rc_ptr< SLdrTargetSelector_NOT >& self) const;

  static void Load(SLdrTargetSelector_NOT& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetSelector_NOT& from, SLdrTargetSelector_NOT& to);
  static SLdrTargetSelector_NOT MakeCopy(const SLdrTargetSelector_NOT& from);
};
CHECK_SIZEOF(SLdrTargetSelector_NOT, 0x18);

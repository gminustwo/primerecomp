#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetSelector.hpp"

class CTargetSelector_AND;

struct SLdrTargetSelector_AND final : SLdrITargetSelector {
  TSLdrVector< rstl::rc_ptr< SLdrITargetSelector > > mSelectors;

  SLdrTargetSelector_AND();
  SLdrTargetSelector_AND(SLdrTargetSelector_AND&& other) = default;
  ~SLdrTargetSelector_AND() override;
  SLdrTargetSelector_AND& operator=(SLdrTargetSelector_AND&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetSelector > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetSelector >& self) const override;
  rstl::auto_ptr< CTargetSelector_AND > BuildTypedef(const rstl::rc_ptr< SLdrTargetSelector_AND >& self) const;

  static void Load(SLdrTargetSelector_AND& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetSelector_AND& from, SLdrTargetSelector_AND& to);
  static SLdrTargetSelector_AND MakeCopy(const SLdrTargetSelector_AND& from);
};
CHECK_SIZEOF(SLdrTargetSelector_AND, 0x30);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetSelector.hpp"

class CTargetSelector_OR;

struct SLdrTargetSelector_OR final : SLdrITargetSelector {
  TSLdrVector< rstl::rc_ptr< SLdrITargetSelector > > mSelectors;

  SLdrTargetSelector_OR();
  SLdrTargetSelector_OR(SLdrTargetSelector_OR&& other) = default;
  ~SLdrTargetSelector_OR() override;
  SLdrTargetSelector_OR& operator=(SLdrTargetSelector_OR&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetSelector > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetSelector >& self) const override;
  rstl::auto_ptr< CTargetSelector_OR > BuildTypedef(const rstl::rc_ptr< SLdrTargetSelector_OR >& self) const;

  static void Load(SLdrTargetSelector_OR& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetSelector_OR& from, SLdrTargetSelector_OR& to);
  static SLdrTargetSelector_OR MakeCopy(const SLdrTargetSelector_OR& from);
};
CHECK_SIZEOF(SLdrTargetSelector_OR, 0x30);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetSelector.hpp"

class CTargetSelectorInRange;

struct SLdrTargetSelectorInRange final : SLdrITargetSelector {
  float mDistance;
  float mExtraDistanceForTarget;

  SLdrTargetSelectorInRange();
  SLdrTargetSelectorInRange(SLdrTargetSelectorInRange&& other) = default;
  ~SLdrTargetSelectorInRange() override;
  SLdrTargetSelectorInRange& operator=(SLdrTargetSelectorInRange&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetSelector > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetSelector >& self) const override;
  rstl::auto_ptr< CTargetSelectorInRange > BuildTypedef(const rstl::rc_ptr< SLdrTargetSelectorInRange >& self) const;

  static void Load(SLdrTargetSelectorInRange& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetSelectorInRange& from, SLdrTargetSelectorInRange& to);
  static SLdrTargetSelectorInRange MakeCopy(const SLdrTargetSelectorInRange& from);
};
CHECK_SIZEOF(SLdrTargetSelectorInRange, 0x10);

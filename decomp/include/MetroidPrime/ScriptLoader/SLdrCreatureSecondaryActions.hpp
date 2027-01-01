#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureAction.hpp"

struct SLdrCreatureSecondaryActions final : SGOComponentProperties {
  TSLdrVector< rstl::rc_ptr< SLdrICreatureAction > > x8_;
  rstl::rc_ptr< STypedefInterfaceProperties > x30_;

  SLdrCreatureSecondaryActions();
  SLdrCreatureSecondaryActions(SLdrCreatureSecondaryActions&& other) = default;
  ~SLdrCreatureSecondaryActions() override;
  SLdrCreatureSecondaryActions& operator=(SLdrCreatureSecondaryActions&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureSecondaryActions& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureSecondaryActions& from, SLdrCreatureSecondaryActions& to);
  static SLdrCreatureSecondaryActions MakeCopy(const SLdrCreatureSecondaryActions& from);
};
CHECK_SIZEOF(SLdrCreatureSecondaryActions, 0x40);

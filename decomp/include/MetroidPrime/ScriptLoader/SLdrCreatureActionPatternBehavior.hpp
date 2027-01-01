#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureActionPattern.hpp"

struct SLdrCreatureActionPatternBehavior final : SGOComponentProperties {
  TSLdrVector< rstl::rc_ptr< SLdrICreatureActionPattern > > x8_;
  rstl::rc_ptr< STypedefInterfaceProperties > x30_;
  CDataEnumValue x40_;
  bool x44_;

  SLdrCreatureActionPatternBehavior();
  SLdrCreatureActionPatternBehavior(SLdrCreatureActionPatternBehavior&& other) = default;
  ~SLdrCreatureActionPatternBehavior() override;
  SLdrCreatureActionPatternBehavior& operator=(SLdrCreatureActionPatternBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureActionPatternBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureActionPatternBehavior& from, SLdrCreatureActionPatternBehavior& to);
  static SLdrCreatureActionPatternBehavior MakeCopy(const SLdrCreatureActionPatternBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureActionPatternBehavior, 0x48);

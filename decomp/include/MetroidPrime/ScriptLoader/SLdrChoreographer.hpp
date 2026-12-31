#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrChoreographySequence.hpp"

struct SLdrChoreographer final : SGOComponentProperties {
  TSLdrVector< SLdrChoreographySequence > x8_;

  SLdrChoreographer();
  SLdrChoreographer(SLdrChoreographer&& other) = default;
  ~SLdrChoreographer() override;
  SLdrChoreographer& operator=(SLdrChoreographer&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrChoreographer& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrChoreographer& from, SLdrChoreographer& to);
  static SLdrChoreographer MakeCopy(const SLdrChoreographer& from);
};
CHECK_SIZEOF(SLdrChoreographer, 0x30);

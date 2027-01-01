#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDestroyableRockMP1Runtime final : SGOComponentProperties {
  SLdrDestroyableRockMP1Runtime();
  SLdrDestroyableRockMP1Runtime(SLdrDestroyableRockMP1Runtime&& other) = default;
  ~SLdrDestroyableRockMP1Runtime() override;
  SLdrDestroyableRockMP1Runtime& operator=(SLdrDestroyableRockMP1Runtime&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDestroyableRockMP1Runtime& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDestroyableRockMP1Runtime& from, SLdrDestroyableRockMP1Runtime& to);
  static SLdrDestroyableRockMP1Runtime MakeCopy(const SLdrDestroyableRockMP1Runtime& from);
};
CHECK_SIZEOF(SLdrDestroyableRockMP1Runtime, 0x8);

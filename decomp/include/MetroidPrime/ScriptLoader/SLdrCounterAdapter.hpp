#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCounterAdapter final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;

  SLdrCounterAdapter();
  SLdrCounterAdapter(SLdrCounterAdapter&& other) = default;
  ~SLdrCounterAdapter() override;
  SLdrCounterAdapter& operator=(SLdrCounterAdapter&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCounterAdapter& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCounterAdapter& from, SLdrCounterAdapter& to);
  static SLdrCounterAdapter MakeCopy(const SLdrCounterAdapter& from);
};
CHECK_SIZEOF(SLdrCounterAdapter, 0x18);

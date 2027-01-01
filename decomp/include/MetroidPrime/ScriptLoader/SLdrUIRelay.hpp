#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrUIRelay final : SGOComponentProperties {
  SLdrUIRelay();
  SLdrUIRelay(SLdrUIRelay&& other) = default;
  ~SLdrUIRelay() override;
  SLdrUIRelay& operator=(SLdrUIRelay&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrUIRelay& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrUIRelay& from, SLdrUIRelay& to);
  static SLdrUIRelay MakeCopy(const SLdrUIRelay& from);
};
CHECK_SIZEOF(SLdrUIRelay, 0x8);

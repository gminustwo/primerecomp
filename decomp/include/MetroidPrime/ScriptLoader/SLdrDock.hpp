#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDock final : SGOComponentProperties {
  SLdrDock();
  SLdrDock(SLdrDock&& other) = default;
  ~SLdrDock() override;
  SLdrDock& operator=(SLdrDock&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDock& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDock& from, SLdrDock& to);
  static SLdrDock MakeCopy(const SLdrDock& from);
};
CHECK_SIZEOF(SLdrDock, 0x8);

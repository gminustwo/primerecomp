#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGlobalWindData.hpp"

struct SLdrWindWaker final : SGOComponentProperties {
  SLdrGlobalWindData mGlobalWindData;
  bool x58_;

  SLdrWindWaker();
  SLdrWindWaker(SLdrWindWaker&& other) = default;
  ~SLdrWindWaker() override;
  SLdrWindWaker& operator=(SLdrWindWaker&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrWindWaker& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWindWaker& from, SLdrWindWaker& to);
  static SLdrWindWaker MakeCopy(const SLdrWindWaker& from);
};
CHECK_SIZEOF(SLdrWindWaker, 0x60);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLabel final : SGOComponentProperties {
  ELdrLabelPositionId mLabelPositionId;

  SLdrLabel();
  SLdrLabel(SLdrLabel&& other) = default;
  ~SLdrLabel() override;
  SLdrLabel& operator=(SLdrLabel&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrLabel& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLabel& from, SLdrLabel& to);
  static SLdrLabel MakeCopy(const SLdrLabel& from);
};
CHECK_SIZEOF(SLdrLabel, 0x10);

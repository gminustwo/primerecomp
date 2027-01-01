#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLightHint final : SGOComponentProperties {
  ELdrLightHintType mLightHintType;

  SLdrLightHint();
  SLdrLightHint(SLdrLightHint&& other) = default;
  ~SLdrLightHint() override;
  SLdrLightHint& operator=(SLdrLightHint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrLightHint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLightHint& from, SLdrLightHint& to);
  static SLdrLightHint MakeCopy(const SLdrLightHint& from);
};
CHECK_SIZEOF(SLdrLightHint, 0x10);

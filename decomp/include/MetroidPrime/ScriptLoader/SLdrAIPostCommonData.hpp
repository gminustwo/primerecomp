#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAIPostCommonData final {
  TSLdrVector< CDataEnumValue > mTypes;

  SLdrAIPostCommonData();
  SLdrAIPostCommonData(SLdrAIPostCommonData&& other) = default;
  ~SLdrAIPostCommonData();
  SLdrAIPostCommonData& operator=(SLdrAIPostCommonData&& other) = default;

  static void Load(SLdrAIPostCommonData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAIPostCommonData& from, SLdrAIPostCommonData& to);
  static SLdrAIPostCommonData MakeCopy(const SLdrAIPostCommonData& from);
};
CHECK_SIZEOF(SLdrAIPostCommonData, 0x28);

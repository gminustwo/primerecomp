#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCommonPositioningData final {
  CDataEnumValue mLogicType;

  SLdrCommonPositioningData();
  SLdrCommonPositioningData(SLdrCommonPositioningData&& other) = default;
  ~SLdrCommonPositioningData();
  SLdrCommonPositioningData& operator=(SLdrCommonPositioningData&& other) = default;

  static void Load(SLdrCommonPositioningData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCommonPositioningData& from, SLdrCommonPositioningData& to);
  static SLdrCommonPositioningData MakeCopy(const SLdrCommonPositioningData& from);
};
CHECK_SIZEOF(SLdrCommonPositioningData, 0x4);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCommonTouchData final {
  CDataEnumBitField x0_;
  CDataEnumBitField x68_;

  SLdrCommonTouchData();
  SLdrCommonTouchData(SLdrCommonTouchData&& other) = default;
  ~SLdrCommonTouchData();
  SLdrCommonTouchData& operator=(SLdrCommonTouchData&& other) = default;

  static void Load(SLdrCommonTouchData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCommonTouchData& from, SLdrCommonTouchData& to);
  static SLdrCommonTouchData MakeCopy(const SLdrCommonTouchData& from);
};
CHECK_SIZEOF(SLdrCommonTouchData, 0xd0);

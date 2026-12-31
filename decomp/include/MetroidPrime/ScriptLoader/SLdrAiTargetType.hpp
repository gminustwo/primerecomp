#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAiTargetType final {
  CDataEnumBitField mTypes;

  SLdrAiTargetType();
  SLdrAiTargetType(SLdrAiTargetType&& other) = default;
  ~SLdrAiTargetType();
  SLdrAiTargetType& operator=(SLdrAiTargetType&& other) = default;

  static void Load(SLdrAiTargetType& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAiTargetType& from, SLdrAiTargetType& to);
  static SLdrAiTargetType MakeCopy(const SLdrAiTargetType& from);
};
CHECK_SIZEOF(SLdrAiTargetType, 0x68);

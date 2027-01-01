#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrWorldType final {
  ELdrWorldTypeEnum mWorldTypeEnum;

  SLdrWorldType();
  SLdrWorldType(SLdrWorldType&& other) = default;
  ~SLdrWorldType();
  SLdrWorldType& operator=(SLdrWorldType&& other) = default;

  static void Load(SLdrWorldType& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWorldType& from, SLdrWorldType& to);
  static SLdrWorldType MakeCopy(const SLdrWorldType& from);
};
CHECK_SIZEOF(SLdrWorldType, 0x4);

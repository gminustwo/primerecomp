#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMaterialType final {
  ELdrMaterialTypeEnum mMaterialTypeEnum;

  SLdrMaterialType();
  SLdrMaterialType(SLdrMaterialType&& other) = default;
  ~SLdrMaterialType();
  SLdrMaterialType& operator=(SLdrMaterialType&& other) = default;

  static void Load(SLdrMaterialType& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMaterialType& from, SLdrMaterialType& to);
  static SLdrMaterialType MakeCopy(const SLdrMaterialType& from);
};
CHECK_SIZEOF(SLdrMaterialType, 0x4);

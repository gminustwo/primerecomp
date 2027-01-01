#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMaterialVariableInfoMP1 final {
  rstl::string x0_;
  rstl::string x18_;

  SLdrMaterialVariableInfoMP1();
  SLdrMaterialVariableInfoMP1(SLdrMaterialVariableInfoMP1&& other) = default;
  ~SLdrMaterialVariableInfoMP1();
  SLdrMaterialVariableInfoMP1& operator=(SLdrMaterialVariableInfoMP1&& other) = default;

  static void Load(SLdrMaterialVariableInfoMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMaterialVariableInfoMP1& from, SLdrMaterialVariableInfoMP1& to);
  static SLdrMaterialVariableInfoMP1 MakeCopy(const SLdrMaterialVariableInfoMP1& from);
};
CHECK_SIZEOF(SLdrMaterialVariableInfoMP1, 0x30);

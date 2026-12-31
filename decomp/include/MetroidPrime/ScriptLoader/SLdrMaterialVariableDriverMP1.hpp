#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMaterialVariableInfoMP1.hpp"

struct SLdrMaterialVariableDriverMP1 final : SGOComponentProperties {
  SLdrMaterialVariableInfoMP1 mMaterialVariableInfoMP1;
  CMayaSpline mSpline;

  SLdrMaterialVariableDriverMP1();
  SLdrMaterialVariableDriverMP1(SLdrMaterialVariableDriverMP1&& other) = default;
  ~SLdrMaterialVariableDriverMP1() override;
  SLdrMaterialVariableDriverMP1& operator=(SLdrMaterialVariableDriverMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMaterialVariableDriverMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMaterialVariableDriverMP1& from, SLdrMaterialVariableDriverMP1& to);
  static SLdrMaterialVariableDriverMP1 MakeCopy(const SLdrMaterialVariableDriverMP1& from);
};
CHECK_SIZEOF(SLdrMaterialVariableDriverMP1, 0x70);

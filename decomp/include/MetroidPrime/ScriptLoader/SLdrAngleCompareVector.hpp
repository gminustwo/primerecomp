#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAngleCompareVector final {
  ELdrAngleCompareVectorType mAngleCompareVectorType;
  ELdrAngleCompareObjectType x4_;
  ELdrAngleCompareObjectType x8_;

  SLdrAngleCompareVector();
  SLdrAngleCompareVector(SLdrAngleCompareVector&& other) = default;
  ~SLdrAngleCompareVector();
  SLdrAngleCompareVector& operator=(SLdrAngleCompareVector&& other) = default;

  static void Load(SLdrAngleCompareVector& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAngleCompareVector& from, SLdrAngleCompareVector& to);
  static SLdrAngleCompareVector MakeCopy(const SLdrAngleCompareVector& from);
};
CHECK_SIZEOF(SLdrAngleCompareVector, 0xc);

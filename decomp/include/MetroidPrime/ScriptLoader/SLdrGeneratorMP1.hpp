#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"

struct SLdrGeneratorMP1 final : SGOComponentProperties {
  SLdrVector_MP1Typedef mOffset;
  int mSpawnCount;
  float mMinScale;
  float mMaxScale;
  bool mNoReuseFollowers;
  bool mNoInheritXf;

  SLdrGeneratorMP1();
  SLdrGeneratorMP1(SLdrGeneratorMP1&& other) = default;
  ~SLdrGeneratorMP1() override;
  SLdrGeneratorMP1& operator=(SLdrGeneratorMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrGeneratorMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGeneratorMP1& from, SLdrGeneratorMP1& to);
  static SLdrGeneratorMP1 MakeCopy(const SLdrGeneratorMP1& from);
};
CHECK_SIZEOF(SLdrGeneratorMP1, 0x28);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFreeCameraMP1 final : SGOComponentProperties {
  SLdrFreeCameraMP1();
  SLdrFreeCameraMP1(SLdrFreeCameraMP1&& other) = default;
  ~SLdrFreeCameraMP1() override;
  SLdrFreeCameraMP1& operator=(SLdrFreeCameraMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFreeCameraMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFreeCameraMP1& from, SLdrFreeCameraMP1& to);
  static SLdrFreeCameraMP1 MakeCopy(const SLdrFreeCameraMP1& from);
};
CHECK_SIZEOF(SLdrFreeCameraMP1, 0x8);

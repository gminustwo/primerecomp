#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDroneLaserMP1Runtime final : SGOComponentProperties {
  SLdrDroneLaserMP1Runtime();
  SLdrDroneLaserMP1Runtime(SLdrDroneLaserMP1Runtime&& other) = default;
  ~SLdrDroneLaserMP1Runtime() override;
  SLdrDroneLaserMP1Runtime& operator=(SLdrDroneLaserMP1Runtime&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDroneLaserMP1Runtime& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDroneLaserMP1Runtime& from, SLdrDroneLaserMP1Runtime& to);
  static SLdrDroneLaserMP1Runtime MakeCopy(const SLdrDroneLaserMP1Runtime& from);
};
CHECK_SIZEOF(SLdrDroneLaserMP1Runtime, 0x8);

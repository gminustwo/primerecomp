#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDrivable final : SGOComponentProperties {
  SLdrDrivable();
  SLdrDrivable(SLdrDrivable&& other) = default;
  ~SLdrDrivable() override;
  SLdrDrivable& operator=(SLdrDrivable&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDrivable& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDrivable& from, SLdrDrivable& to);
  static SLdrDrivable MakeCopy(const SLdrDrivable& from);
};
CHECK_SIZEOF(SLdrDrivable, 0x8);

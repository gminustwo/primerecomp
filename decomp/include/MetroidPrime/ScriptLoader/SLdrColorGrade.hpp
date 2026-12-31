#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrColorGrade final : SGOComponentProperties {
  CObjectId x8_;

  SLdrColorGrade();
  SLdrColorGrade(SLdrColorGrade&& other) = default;
  ~SLdrColorGrade() override;
  SLdrColorGrade& operator=(SLdrColorGrade&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrColorGrade& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrColorGrade& from, SLdrColorGrade& to);
  static SLdrColorGrade MakeCopy(const SLdrColorGrade& from);
};
CHECK_SIZEOF(SLdrColorGrade, 0x18);

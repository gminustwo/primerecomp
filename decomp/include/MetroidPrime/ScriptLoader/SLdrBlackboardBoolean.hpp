#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBlackboardBoolean final : SGOComponentProperties {
  CDataEnumValue x8_;
  bool xc_;

  SLdrBlackboardBoolean();
  SLdrBlackboardBoolean(SLdrBlackboardBoolean&& other) = default;
  ~SLdrBlackboardBoolean() override;
  SLdrBlackboardBoolean& operator=(SLdrBlackboardBoolean&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBlackboardBoolean& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBlackboardBoolean& from, SLdrBlackboardBoolean& to);
  static SLdrBlackboardBoolean MakeCopy(const SLdrBlackboardBoolean& from);
};
CHECK_SIZEOF(SLdrBlackboardBoolean, 0x10);

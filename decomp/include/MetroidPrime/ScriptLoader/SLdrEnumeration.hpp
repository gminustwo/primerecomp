#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrEnumeration final : SGOComponentProperties {
  CDataEnumValue x8_;
  bool xc_;
  bool xd_;

  SLdrEnumeration();
  SLdrEnumeration(SLdrEnumeration&& other) = default;
  ~SLdrEnumeration() override;
  SLdrEnumeration& operator=(SLdrEnumeration&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrEnumeration& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEnumeration& from, SLdrEnumeration& to);
  static SLdrEnumeration MakeCopy(const SLdrEnumeration& from);
};
CHECK_SIZEOF(SLdrEnumeration, 0x10);

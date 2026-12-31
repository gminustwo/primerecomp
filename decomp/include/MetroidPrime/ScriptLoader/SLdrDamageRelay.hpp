#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDamageRelay final : SGOComponentProperties {
  float x8_;
  uint xc_;
  bool x10_;

  SLdrDamageRelay();
  SLdrDamageRelay(SLdrDamageRelay&& other) = default;
  ~SLdrDamageRelay() override;
  SLdrDamageRelay& operator=(SLdrDamageRelay&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDamageRelay& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDamageRelay& from, SLdrDamageRelay& to);
  static SLdrDamageRelay MakeCopy(const SLdrDamageRelay& from);
};
CHECK_SIZEOF(SLdrDamageRelay, 0x18);

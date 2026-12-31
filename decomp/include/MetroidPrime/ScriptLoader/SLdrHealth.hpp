#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageVulnerability.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageVulnerabilityWithDataEnum.hpp"

struct SLdrHealth final : SGOComponentProperties {
  SLdrDamageVulnerability mDamageVulnerability;
  TSLdrVector< SLdrDamageVulnerabilityWithDataEnum > x80_;
  uint xa8_;
  bool xac_;
  bool xad_;
  bool xae_;

  SLdrHealth();
  SLdrHealth(SLdrHealth&& other) = default;
  ~SLdrHealth() override;
  SLdrHealth& operator=(SLdrHealth&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrHealth& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHealth& from, SLdrHealth& to);
  static SLdrHealth MakeCopy(const SLdrHealth& from);
};
CHECK_SIZEOF(SLdrHealth, 0xb0);

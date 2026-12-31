#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDamageTypeVulnerabilities final {
  float x0_;
  float x4_;
  float x8_;
  float xc_;
  float x10_;
  bool x14_;
  bool x15_;
  bool x16_;
  bool x17_;
  bool x18_;

  SLdrDamageTypeVulnerabilities();
  SLdrDamageTypeVulnerabilities(SLdrDamageTypeVulnerabilities&& other) = default;
  ~SLdrDamageTypeVulnerabilities();
  SLdrDamageTypeVulnerabilities& operator=(SLdrDamageTypeVulnerabilities&& other) = default;

  static void Load(SLdrDamageTypeVulnerabilities& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDamageTypeVulnerabilities& from, SLdrDamageTypeVulnerabilities& to);
  static SLdrDamageTypeVulnerabilities MakeCopy(const SLdrDamageTypeVulnerabilities& from);
};
CHECK_SIZEOF(SLdrDamageTypeVulnerabilities, 0x1c);

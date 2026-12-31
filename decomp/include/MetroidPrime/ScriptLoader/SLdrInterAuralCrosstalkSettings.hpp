#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrInterAuralCrosstalkSettings final {
  float x0_;
  bool x4_;

  SLdrInterAuralCrosstalkSettings();
  SLdrInterAuralCrosstalkSettings(SLdrInterAuralCrosstalkSettings&& other) = default;
  ~SLdrInterAuralCrosstalkSettings();
  SLdrInterAuralCrosstalkSettings& operator=(SLdrInterAuralCrosstalkSettings&& other) = default;

  static void Load(SLdrInterAuralCrosstalkSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrInterAuralCrosstalkSettings& from, SLdrInterAuralCrosstalkSettings& to);
  static SLdrInterAuralCrosstalkSettings MakeCopy(const SLdrInterAuralCrosstalkSettings& from);
};
CHECK_SIZEOF(SLdrInterAuralCrosstalkSettings, 0x8);

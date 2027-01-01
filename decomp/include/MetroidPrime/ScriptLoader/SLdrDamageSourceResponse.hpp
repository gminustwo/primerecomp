#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDamageSourceResponse final {
  ELdrDamageSource mDamageSource;
  ELdrDamageVulnerabilityResponse mDamageVulnerabilityResponse;

  SLdrDamageSourceResponse();
  SLdrDamageSourceResponse(SLdrDamageSourceResponse&& other) = default;
  ~SLdrDamageSourceResponse();
  SLdrDamageSourceResponse& operator=(SLdrDamageSourceResponse&& other) = default;

  static void Load(SLdrDamageSourceResponse& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDamageSourceResponse& from, SLdrDamageSourceResponse& to);
  static SLdrDamageSourceResponse MakeCopy(const SLdrDamageSourceResponse& from);
};
CHECK_SIZEOF(SLdrDamageSourceResponse, 0x8);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAttackTypeResponse final {
  CDataEnumValue x0_;
  ELdrDamageVulnerabilityResponse mDamageVulnerabilityResponse;

  SLdrAttackTypeResponse();
  SLdrAttackTypeResponse(SLdrAttackTypeResponse&& other) = default;
  ~SLdrAttackTypeResponse();
  SLdrAttackTypeResponse& operator=(SLdrAttackTypeResponse&& other) = default;

  static void Load(SLdrAttackTypeResponse& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAttackTypeResponse& from, SLdrAttackTypeResponse& to);
  static SLdrAttackTypeResponse MakeCopy(const SLdrAttackTypeResponse& from);
};
CHECK_SIZEOF(SLdrAttackTypeResponse, 0x8);

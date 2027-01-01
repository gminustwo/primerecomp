#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFactionResponse final {
  CDataEnumValue x0_;
  ELdrResponse mResponse;

  SLdrFactionResponse();
  SLdrFactionResponse(SLdrFactionResponse&& other) = default;
  ~SLdrFactionResponse();
  SLdrFactionResponse& operator=(SLdrFactionResponse&& other) = default;

  static void Load(SLdrFactionResponse& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFactionResponse& from, SLdrFactionResponse& to);
  static SLdrFactionResponse MakeCopy(const SLdrFactionResponse& from);
};
CHECK_SIZEOF(SLdrFactionResponse, 0x8);

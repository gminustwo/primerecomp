#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrHUDSuppressor final : SGOComponentProperties {
  SLdrHUDSuppressor();
  SLdrHUDSuppressor(SLdrHUDSuppressor&& other) = default;
  ~SLdrHUDSuppressor() override;
  SLdrHUDSuppressor& operator=(SLdrHUDSuppressor&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrHUDSuppressor& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHUDSuppressor& from, SLdrHUDSuppressor& to);
  static SLdrHUDSuppressor MakeCopy(const SLdrHUDSuppressor& from);
};
CHECK_SIZEOF(SLdrHUDSuppressor, 0x8);

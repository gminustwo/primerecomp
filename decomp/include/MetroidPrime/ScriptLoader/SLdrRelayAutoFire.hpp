#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRelayAutoFire final : SGOComponentProperties {
  SLdrRelayAutoFire();
  SLdrRelayAutoFire(SLdrRelayAutoFire&& other) = default;
  ~SLdrRelayAutoFire() override;
  SLdrRelayAutoFire& operator=(SLdrRelayAutoFire&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRelayAutoFire& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRelayAutoFire& from, SLdrRelayAutoFire& to);
  static SLdrRelayAutoFire MakeCopy(const SLdrRelayAutoFire& from);
};
CHECK_SIZEOF(SLdrRelayAutoFire, 0x8);

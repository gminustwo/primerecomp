#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRelayChoreography final : SGOComponentProperties {
  SLdrRelayChoreography();
  SLdrRelayChoreography(SLdrRelayChoreography&& other) = default;
  ~SLdrRelayChoreography() override;
  SLdrRelayChoreography& operator=(SLdrRelayChoreography&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRelayChoreography& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRelayChoreography& from, SLdrRelayChoreography& to);
  static SLdrRelayChoreography MakeCopy(const SLdrRelayChoreography& from);
};
CHECK_SIZEOF(SLdrRelayChoreography, 0x8);

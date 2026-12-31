#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRumbleEffectData.hpp"

struct SLdrRumbleEffectsDefinition final : SGOComponentProperties {
  TSLdrVector< SLdrRumbleEffectData > x8_;
  uint x30_;

  SLdrRumbleEffectsDefinition();
  SLdrRumbleEffectsDefinition(SLdrRumbleEffectsDefinition&& other) = default;
  ~SLdrRumbleEffectsDefinition() override;
  SLdrRumbleEffectsDefinition& operator=(SLdrRumbleEffectsDefinition&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRumbleEffectsDefinition& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRumbleEffectsDefinition& from, SLdrRumbleEffectsDefinition& to);
  static SLdrRumbleEffectsDefinition MakeCopy(const SLdrRumbleEffectsDefinition& from);
};
CHECK_SIZEOF(SLdrRumbleEffectsDefinition, 0x38);

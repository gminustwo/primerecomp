#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSoundPitchModifier final : SGOComponentProperties {
  CMayaSpline mSpline;
  bool x40_;
  bool x41_;

  SLdrSoundPitchModifier();
  SLdrSoundPitchModifier(SLdrSoundPitchModifier&& other) = default;
  ~SLdrSoundPitchModifier() override;
  SLdrSoundPitchModifier& operator=(SLdrSoundPitchModifier&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSoundPitchModifier& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSoundPitchModifier& from, SLdrSoundPitchModifier& to);
  static SLdrSoundPitchModifier MakeCopy(const SLdrSoundPitchModifier& from);
};
CHECK_SIZEOF(SLdrSoundPitchModifier, 0x48);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSoundLevelMeterSettings final {
  ELdrMeterMode mMeterMode;

  SLdrSoundLevelMeterSettings();
  SLdrSoundLevelMeterSettings(SLdrSoundLevelMeterSettings&& other) = default;
  ~SLdrSoundLevelMeterSettings();
  SLdrSoundLevelMeterSettings& operator=(SLdrSoundLevelMeterSettings&& other) = default;

  static void Load(SLdrSoundLevelMeterSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSoundLevelMeterSettings& from, SLdrSoundLevelMeterSettings& to);
  static SLdrSoundLevelMeterSettings MakeCopy(const SLdrSoundLevelMeterSettings& from);
};
CHECK_SIZEOF(SLdrSoundLevelMeterSettings, 0x4);

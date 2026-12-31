#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAudioCrossfadeSettings final {
  CMayaSpline mSpline;
  ELdrAudioCrossfadeMode mAudioCrossfadeMode;

  SLdrAudioCrossfadeSettings();
  SLdrAudioCrossfadeSettings(SLdrAudioCrossfadeSettings&& other) = default;
  ~SLdrAudioCrossfadeSettings();
  SLdrAudioCrossfadeSettings& operator=(SLdrAudioCrossfadeSettings&& other) = default;

  static void Load(SLdrAudioCrossfadeSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioCrossfadeSettings& from, SLdrAudioCrossfadeSettings& to);
  static SLdrAudioCrossfadeSettings MakeCopy(const SLdrAudioCrossfadeSettings& from);
};
CHECK_SIZEOF(SLdrAudioCrossfadeSettings, 0x40);

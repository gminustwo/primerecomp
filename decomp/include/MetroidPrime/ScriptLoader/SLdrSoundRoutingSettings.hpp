#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSoundRoutingSettings final {
  ELdrSoundRoutingMode mSoundRoutingMode;
  float x4_;
  float x8_;
  float xc_;

  SLdrSoundRoutingSettings();
  SLdrSoundRoutingSettings(SLdrSoundRoutingSettings&& other) = default;
  ~SLdrSoundRoutingSettings();
  SLdrSoundRoutingSettings& operator=(SLdrSoundRoutingSettings&& other) = default;

  static void Load(SLdrSoundRoutingSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSoundRoutingSettings& from, SLdrSoundRoutingSettings& to);
  static SLdrSoundRoutingSettings MakeCopy(const SLdrSoundRoutingSettings& from);
};
CHECK_SIZEOF(SLdrSoundRoutingSettings, 0x10);

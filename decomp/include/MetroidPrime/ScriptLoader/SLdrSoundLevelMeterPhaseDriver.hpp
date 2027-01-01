#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioBusSelectionSettings.hpp"

struct SLdrSoundLevelMeterPhaseDriver final : SGOComponentProperties {
  SLdrAudioBusSelectionSettings mAudioBusSelectionSettings;
  int x48_;
  float x4c_;
  float x50_;
  float x54_;
  float x58_;
  bool x5c_;

  SLdrSoundLevelMeterPhaseDriver();
  SLdrSoundLevelMeterPhaseDriver(SLdrSoundLevelMeterPhaseDriver&& other) = default;
  ~SLdrSoundLevelMeterPhaseDriver() override;
  SLdrSoundLevelMeterPhaseDriver& operator=(SLdrSoundLevelMeterPhaseDriver&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSoundLevelMeterPhaseDriver& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSoundLevelMeterPhaseDriver& from, SLdrSoundLevelMeterPhaseDriver& to);
  static SLdrSoundLevelMeterPhaseDriver MakeCopy(const SLdrSoundLevelMeterPhaseDriver& from);
};
CHECK_SIZEOF(SLdrSoundLevelMeterPhaseDriver, 0x60);

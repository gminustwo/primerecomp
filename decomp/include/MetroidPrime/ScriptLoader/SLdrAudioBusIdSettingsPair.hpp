#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioBusSettings.hpp"

struct SLdrAudioBusIdSettingsPair final {
  CObjectId x0_;
  uchar x10_;
  SLdrAudioBusSettings mAudioBusSettings;

  SLdrAudioBusIdSettingsPair();
  SLdrAudioBusIdSettingsPair(SLdrAudioBusIdSettingsPair&& other) = default;
  ~SLdrAudioBusIdSettingsPair();
  SLdrAudioBusIdSettingsPair& operator=(SLdrAudioBusIdSettingsPair&& other) = default;

  static void Load(SLdrAudioBusIdSettingsPair& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioBusIdSettingsPair& from, SLdrAudioBusIdSettingsPair& to);
  static SLdrAudioBusIdSettingsPair MakeCopy(const SLdrAudioBusIdSettingsPair& from);
};
CHECK_SIZEOF(SLdrAudioBusIdSettingsPair, 0x60);

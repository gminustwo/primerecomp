#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAudioBusSelectionSettings final {
  CObjectId x0_;
  TSLdrVector< uchar > x10_;
  ELdrAudioBusSettingsApplyMode mAudioBusSettingsApplyMode;
  bool x3c_;

  SLdrAudioBusSelectionSettings();
  SLdrAudioBusSelectionSettings(SLdrAudioBusSelectionSettings&& other) = default;
  ~SLdrAudioBusSelectionSettings();
  SLdrAudioBusSelectionSettings& operator=(SLdrAudioBusSelectionSettings&& other) = default;

  static void Load(SLdrAudioBusSelectionSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioBusSelectionSettings& from, SLdrAudioBusSelectionSettings& to);
  static SLdrAudioBusSelectionSettings MakeCopy(const SLdrAudioBusSelectionSettings& from);
};
CHECK_SIZEOF(SLdrAudioBusSelectionSettings, 0x40);

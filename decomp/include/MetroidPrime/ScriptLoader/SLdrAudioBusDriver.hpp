#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioBusDriverSettings.hpp"

struct SLdrAudioBusDriver final : SGOComponentProperties {
  TSLdrVector< SLdrAudioBusDriverSettings > x8_;
  bool x30_;

  SLdrAudioBusDriver();
  SLdrAudioBusDriver(SLdrAudioBusDriver&& other) = default;
  ~SLdrAudioBusDriver() override;
  SLdrAudioBusDriver& operator=(SLdrAudioBusDriver&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAudioBusDriver& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioBusDriver& from, SLdrAudioBusDriver& to);
  static SLdrAudioBusDriver MakeCopy(const SLdrAudioBusDriver& from);
};
CHECK_SIZEOF(SLdrAudioBusDriver, 0x38);

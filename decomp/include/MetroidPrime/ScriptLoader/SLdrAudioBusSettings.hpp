#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAudioBusSettings final {
  rstl::string x0_;
  rstl::string x18_;
  int x30_;
  float x34_;
  float x38_;
  uint x3c_;
  bool x40_;
  bool x41_;
  bool x42_;

  SLdrAudioBusSettings();
  SLdrAudioBusSettings(SLdrAudioBusSettings&& other) = default;
  ~SLdrAudioBusSettings();
  SLdrAudioBusSettings& operator=(SLdrAudioBusSettings&& other) = default;

  static void Load(SLdrAudioBusSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioBusSettings& from, SLdrAudioBusSettings& to);
  static SLdrAudioBusSettings MakeCopy(const SLdrAudioBusSettings& from);
};
CHECK_SIZEOF(SLdrAudioBusSettings, 0x48);

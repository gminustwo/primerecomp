#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAudioBusDriverSettings final {
  CObjectId x0_;
  TSLdrVector< uchar > x10_;
  CMayaSpline x38_;
  CMayaSpline x70_;
  rstl::string xa8_;
  CMayaSpline xc0_;
  CMayaSpline xf8_;
  CMayaSpline x130_;
  CMayaSpline x168_;
  rstl::string x1a0_;
  CMayaSpline x1b8_;
  float x1f0_;
  float x1f4_;
  ELdrAudioBusSettingsApplyMode mAudioBusSettingsApplyMode;
  int x1fc_;
  ELdrAudioBusParameterType mAudioBusParameterType;
  ELdrAudioBusDriverPolicy mAudioBusDriverPolicy;
  bool x208_;
  bool x209_;
  bool x20a_;

  SLdrAudioBusDriverSettings();
  SLdrAudioBusDriverSettings(SLdrAudioBusDriverSettings&& other) = default;
  ~SLdrAudioBusDriverSettings();
  SLdrAudioBusDriverSettings& operator=(SLdrAudioBusDriverSettings&& other) = default;

  static void Load(SLdrAudioBusDriverSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioBusDriverSettings& from, SLdrAudioBusDriverSettings& to);
  static SLdrAudioBusDriverSettings MakeCopy(const SLdrAudioBusDriverSettings& from);
};
CHECK_SIZEOF(SLdrAudioBusDriverSettings, 0x210);

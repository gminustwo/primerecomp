#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrOverdriveSettings final {
  CMayaSpline x0_;
  CMayaSpline x38_;
  ELdrDistortionType mDistortionType;
  uint x74_;
  uint x78_;

  SLdrOverdriveSettings();
  SLdrOverdriveSettings(SLdrOverdriveSettings&& other) = default;
  ~SLdrOverdriveSettings();
  SLdrOverdriveSettings& operator=(SLdrOverdriveSettings&& other) = default;

  static void Load(SLdrOverdriveSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrOverdriveSettings& from, SLdrOverdriveSettings& to);
  static SLdrOverdriveSettings MakeCopy(const SLdrOverdriveSettings& from);
};
CHECK_SIZEOF(SLdrOverdriveSettings, 0x80);

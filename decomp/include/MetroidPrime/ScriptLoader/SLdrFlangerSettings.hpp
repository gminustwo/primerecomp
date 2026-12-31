#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFlangerSettings final {
  CMayaSpline x0_;
  CMayaSpline x38_;
  CMayaSpline x70_;
  CMayaSpline xa8_;
  CMayaSpline xe0_;
  float x118_;
  uint x11c_;
  float x120_;
  uint x124_;
  uint x128_;

  SLdrFlangerSettings();
  SLdrFlangerSettings(SLdrFlangerSettings&& other) = default;
  ~SLdrFlangerSettings();
  SLdrFlangerSettings& operator=(SLdrFlangerSettings&& other) = default;

  static void Load(SLdrFlangerSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlangerSettings& from, SLdrFlangerSettings& to);
  static SLdrFlangerSettings MakeCopy(const SLdrFlangerSettings& from);
};
CHECK_SIZEOF(SLdrFlangerSettings, 0x130);

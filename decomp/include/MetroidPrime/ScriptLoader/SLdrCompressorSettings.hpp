#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCompressorSettings final {
  CMayaSpline x0_;
  CMayaSpline x38_;
  CMayaSpline x70_;
  CMayaSpline xa8_;
  float xe0_;
  float xe4_;
  float xe8_;
  float xec_;
  float xf0_;
  float xf4_;
  bool xf8_;

  SLdrCompressorSettings();
  SLdrCompressorSettings(SLdrCompressorSettings&& other) = default;
  ~SLdrCompressorSettings();
  SLdrCompressorSettings& operator=(SLdrCompressorSettings&& other) = default;

  static void Load(SLdrCompressorSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCompressorSettings& from, SLdrCompressorSettings& to);
  static SLdrCompressorSettings MakeCopy(const SLdrCompressorSettings& from);
};
CHECK_SIZEOF(SLdrCompressorSettings, 0x100);

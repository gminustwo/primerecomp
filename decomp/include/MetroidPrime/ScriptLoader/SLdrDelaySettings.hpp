#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDelaySettings final {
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

  SLdrDelaySettings();
  SLdrDelaySettings(SLdrDelaySettings&& other) = default;
  ~SLdrDelaySettings();
  SLdrDelaySettings& operator=(SLdrDelaySettings&& other) = default;

  static void Load(SLdrDelaySettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDelaySettings& from, SLdrDelaySettings& to);
  static SLdrDelaySettings MakeCopy(const SLdrDelaySettings& from);
};
CHECK_SIZEOF(SLdrDelaySettings, 0xf8);

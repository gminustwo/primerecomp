#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLumaIntensity final {
  float x0_;

  SLdrLumaIntensity();
  SLdrLumaIntensity(SLdrLumaIntensity&& other) = default;
  ~SLdrLumaIntensity();
  SLdrLumaIntensity& operator=(SLdrLumaIntensity&& other) = default;

  static void Load(SLdrLumaIntensity& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLumaIntensity& from, SLdrLumaIntensity& to);
  static SLdrLumaIntensity MakeCopy(const SLdrLumaIntensity& from);
};
CHECK_SIZEOF(SLdrLumaIntensity, 0x4);

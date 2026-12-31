#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLightGoboAnim final {
  uint x0_;
  uint x4_;
  uint x8_;
  uint xc_;
  uint x10_;
  uint x14_;
  float x18_;
  float x1c_;

  SLdrLightGoboAnim();
  SLdrLightGoboAnim(SLdrLightGoboAnim&& other) = default;
  ~SLdrLightGoboAnim();
  SLdrLightGoboAnim& operator=(SLdrLightGoboAnim&& other) = default;

  static void Load(SLdrLightGoboAnim& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLightGoboAnim& from, SLdrLightGoboAnim& to);
  static SLdrLightGoboAnim MakeCopy(const SLdrLightGoboAnim& from);
};
CHECK_SIZEOF(SLdrLightGoboAnim, 0x20);

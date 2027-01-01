#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLightGoboRadialAnim final {
  CColor4f x0_;
  CColor4f x10_;
  float x20_;
  uint x24_;
  float x28_;
  float x2c_;
  float x30_;
  float x34_;
  float x38_;
  float x3c_;

  SLdrLightGoboRadialAnim();
  SLdrLightGoboRadialAnim(SLdrLightGoboRadialAnim&& other) = default;
  ~SLdrLightGoboRadialAnim();
  SLdrLightGoboRadialAnim& operator=(SLdrLightGoboRadialAnim&& other) = default;

  static void Load(SLdrLightGoboRadialAnim& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLightGoboRadialAnim& from, SLdrLightGoboRadialAnim& to);
  static SLdrLightGoboRadialAnim MakeCopy(const SLdrLightGoboRadialAnim& from);
};
CHECK_SIZEOF(SLdrLightGoboRadialAnim, 0x40);

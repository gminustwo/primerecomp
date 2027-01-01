#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlags4_MP1Typedef.hpp"

struct SLdrAmplitude_MP1Typedef final {
  SLdrFlags4_MP1Typedef mFlags4;
  float mAttackTime;
  float mSustainTime;
  float mDuration;
  float mMagnitude;

  SLdrAmplitude_MP1Typedef();
  SLdrAmplitude_MP1Typedef(SLdrAmplitude_MP1Typedef&& other) = default;
  ~SLdrAmplitude_MP1Typedef();
  SLdrAmplitude_MP1Typedef& operator=(SLdrAmplitude_MP1Typedef&& other) = default;

  static void Load(SLdrAmplitude_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAmplitude_MP1Typedef& from, SLdrAmplitude_MP1Typedef& to);
  static SLdrAmplitude_MP1Typedef MakeCopy(const SLdrAmplitude_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrAmplitude_MP1Typedef, 0x14);

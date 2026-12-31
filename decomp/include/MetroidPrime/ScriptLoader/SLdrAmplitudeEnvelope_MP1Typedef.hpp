#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAmplitudeEnvelope_MP1Typedef final {
  float mAttackTime;
  float mSustainTime;
  float mDuration;
  float mMagnitude;

  SLdrAmplitudeEnvelope_MP1Typedef();
  SLdrAmplitudeEnvelope_MP1Typedef(SLdrAmplitudeEnvelope_MP1Typedef&& other) = default;
  ~SLdrAmplitudeEnvelope_MP1Typedef();
  SLdrAmplitudeEnvelope_MP1Typedef& operator=(SLdrAmplitudeEnvelope_MP1Typedef&& other) = default;

  static void Load(SLdrAmplitudeEnvelope_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAmplitudeEnvelope_MP1Typedef& from, SLdrAmplitudeEnvelope_MP1Typedef& to);
  static SLdrAmplitudeEnvelope_MP1Typedef MakeCopy(const SLdrAmplitudeEnvelope_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrAmplitudeEnvelope_MP1Typedef, 0x10);

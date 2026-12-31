#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCharged_MP1Typedef final {
  int mPower;
  int mIce;
  int mWave;
  int mPlasma;
  int mDeflection;
  bool x14_;

  SLdrCharged_MP1Typedef();
  SLdrCharged_MP1Typedef(SLdrCharged_MP1Typedef&& other) = default;
  ~SLdrCharged_MP1Typedef();
  SLdrCharged_MP1Typedef& operator=(SLdrCharged_MP1Typedef&& other) = default;

  static void Load(SLdrCharged_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCharged_MP1Typedef& from, SLdrCharged_MP1Typedef& to);
  static SLdrCharged_MP1Typedef MakeCopy(const SLdrCharged_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrCharged_MP1Typedef, 0x18);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrInterpolateFlags_MP1Typedef.hpp"

struct SLdrAngularSpeed2_MP1Typedef final {
  SLdrInterpolateFlags_MP1Typedef mInterpolateFlags;
  int mInput;
  float mLowOut;
  float mHighOut;
  float mLowIn;
  float mHighIn;

  SLdrAngularSpeed2_MP1Typedef();
  SLdrAngularSpeed2_MP1Typedef(SLdrAngularSpeed2_MP1Typedef&& other) = default;
  ~SLdrAngularSpeed2_MP1Typedef();
  SLdrAngularSpeed2_MP1Typedef& operator=(SLdrAngularSpeed2_MP1Typedef&& other) = default;

  static void Load(SLdrAngularSpeed2_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAngularSpeed2_MP1Typedef& from, SLdrAngularSpeed2_MP1Typedef& to);
  static SLdrAngularSpeed2_MP1Typedef MakeCopy(const SLdrAngularSpeed2_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrAngularSpeed2_MP1Typedef, 0x18);

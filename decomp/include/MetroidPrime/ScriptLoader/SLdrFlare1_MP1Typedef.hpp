#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColor_MP1Typedef.hpp"

struct SLdrFlare1_MP1Typedef final {
  CObjectId mTexture;
  SLdrColor_MP1Typedef mColor;
  float mPosition;
  float mScale;
  bool x28_;

  SLdrFlare1_MP1Typedef();
  SLdrFlare1_MP1Typedef(SLdrFlare1_MP1Typedef&& other) = default;
  ~SLdrFlare1_MP1Typedef();
  SLdrFlare1_MP1Typedef& operator=(SLdrFlare1_MP1Typedef&& other) = default;

  static void Load(SLdrFlare1_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlare1_MP1Typedef& from, SLdrFlare1_MP1Typedef& to);
  static SLdrFlare1_MP1Typedef MakeCopy(const SLdrFlare1_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrFlare1_MP1Typedef, 0x2c);

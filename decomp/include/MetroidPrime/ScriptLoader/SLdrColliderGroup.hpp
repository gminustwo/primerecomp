#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrColliderGroup final {
  int mColliderCount;
  float mDistance;
  int mCastsPerFrame;
  int mObscuredCount;
  float mLowerHeightFactor;
  float mUpperHeightFactor;

  SLdrColliderGroup();
  SLdrColliderGroup(SLdrColliderGroup&& other) = default;
  ~SLdrColliderGroup();
  SLdrColliderGroup& operator=(SLdrColliderGroup&& other) = default;

  static void Load(SLdrColliderGroup& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrColliderGroup& from, SLdrColliderGroup& to);
  static SLdrColliderGroup MakeCopy(const SLdrColliderGroup& from);
};
CHECK_SIZEOF(SLdrColliderGroup, 0x18);

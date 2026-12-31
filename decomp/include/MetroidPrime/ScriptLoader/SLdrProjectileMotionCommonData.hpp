#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrProjectileMotionCommonData final {
  CDataEnumValue x0_;
  bool mIsBounceAllowed;
  bool mIsReflectAllowed;

  SLdrProjectileMotionCommonData();
  SLdrProjectileMotionCommonData(SLdrProjectileMotionCommonData&& other) = default;
  ~SLdrProjectileMotionCommonData();
  SLdrProjectileMotionCommonData& operator=(SLdrProjectileMotionCommonData&& other) = default;

  static void Load(SLdrProjectileMotionCommonData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectileMotionCommonData& from, SLdrProjectileMotionCommonData& to);
  static SLdrProjectileMotionCommonData MakeCopy(const SLdrProjectileMotionCommonData& from);
};
CHECK_SIZEOF(SLdrProjectileMotionCommonData, 0x8);

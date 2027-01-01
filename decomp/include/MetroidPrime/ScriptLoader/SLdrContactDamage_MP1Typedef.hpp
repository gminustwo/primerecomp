#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrContactDamage_MP1Typedef final {
  CObjectId x0_;
  int mWeaponType;
  float mDamage;
  float mRadius;
  float mKnockback;
  float x20_;
  bool x24_;

  SLdrContactDamage_MP1Typedef();
  SLdrContactDamage_MP1Typedef(SLdrContactDamage_MP1Typedef&& other) = default;
  ~SLdrContactDamage_MP1Typedef();
  SLdrContactDamage_MP1Typedef& operator=(SLdrContactDamage_MP1Typedef&& other) = default;

  static void Load(SLdrContactDamage_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrContactDamage_MP1Typedef& from, SLdrContactDamage_MP1Typedef& to);
  static SLdrContactDamage_MP1Typedef MakeCopy(const SLdrContactDamage_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrContactDamage_MP1Typedef, 0x28);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFar_MP1Typedef final {
  float mLurk;
  float mTaunt;
  float mAttack;
  float mMove;
  float mLurkTime;
  float mChargeAttack;
  int mNumBolts;
  bool x1c_;

  SLdrFar_MP1Typedef();
  SLdrFar_MP1Typedef(SLdrFar_MP1Typedef&& other) = default;
  ~SLdrFar_MP1Typedef();
  SLdrFar_MP1Typedef& operator=(SLdrFar_MP1Typedef&& other) = default;

  static void Load(SLdrFar_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFar_MP1Typedef& from, SLdrFar_MP1Typedef& to);
  static SLdrFar_MP1Typedef MakeCopy(const SLdrFar_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrFar_MP1Typedef, 0x20);

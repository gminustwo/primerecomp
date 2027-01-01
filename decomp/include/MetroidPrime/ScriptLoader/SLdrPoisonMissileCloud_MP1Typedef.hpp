#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"

struct SLdrPoisonMissileCloud_MP1Typedef final {
  CObjectId mParticle;
  CObjectId mTexture;
  SLdrContactDamage_MP1Typedef mContactDamage;
  CMayaSpline mSpline;
  float x80_;
  float x84_;
  float x88_;
  bool x8c_;
  bool x8d_;
  bool x8e_;
  bool x8f_;
  bool x90_;

  SLdrPoisonMissileCloud_MP1Typedef();
  SLdrPoisonMissileCloud_MP1Typedef(SLdrPoisonMissileCloud_MP1Typedef&& other) = default;
  ~SLdrPoisonMissileCloud_MP1Typedef();
  SLdrPoisonMissileCloud_MP1Typedef& operator=(SLdrPoisonMissileCloud_MP1Typedef&& other) = default;

  static void Load(SLdrPoisonMissileCloud_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPoisonMissileCloud_MP1Typedef& from, SLdrPoisonMissileCloud_MP1Typedef& to);
  static SLdrPoisonMissileCloud_MP1Typedef MakeCopy(const SLdrPoisonMissileCloud_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrPoisonMissileCloud_MP1Typedef, 0x98);

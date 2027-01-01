#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntroBossAttack_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSecondaryEffect_MP1Typedef.hpp"

struct SLdrIcePQAttack_MP1Typedef final {
  SLdrIntroBossAttack_MP1Typedef mIntroBossAttack;
  CObjectId x8c_;
  SLdrContactDamage_MP1Typedef x9c_;
  SLdrSecondaryEffect_MP1Typedef mSecondaryEffect;
  SLdrContactDamage_MP1Typedef x148_;
  CObjectId x170_;
  float x180_;

  SLdrIcePQAttack_MP1Typedef();
  SLdrIcePQAttack_MP1Typedef(SLdrIcePQAttack_MP1Typedef&& other) = default;
  ~SLdrIcePQAttack_MP1Typedef();
  SLdrIcePQAttack_MP1Typedef& operator=(SLdrIcePQAttack_MP1Typedef&& other) = default;

  static void Load(SLdrIcePQAttack_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrIcePQAttack_MP1Typedef& from, SLdrIcePQAttack_MP1Typedef& to);
  static SLdrIcePQAttack_MP1Typedef MakeCopy(const SLdrIcePQAttack_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrIcePQAttack_MP1Typedef, 0x184);

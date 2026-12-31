#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrBurrowerMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  CObjectId mJumpParticle;
  CObjectId mTrailParticle;
  CObjectId mProjectile;
  CObjectId mVisorParticle;
  CObjectId mVisorSfx;
  CObjectId mDeathExplosionParticle;
  SLdrContactDamage_MP1Typedef mProjectileDamage;

  SLdrBurrowerMP1();
  SLdrBurrowerMP1(SLdrBurrowerMP1&& other) = default;
  ~SLdrBurrowerMP1() override;
  SLdrBurrowerMP1& operator=(SLdrBurrowerMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBurrowerMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBurrowerMP1& from, SLdrBurrowerMP1& to);
  static SLdrBurrowerMP1 MakeCopy(const SLdrBurrowerMP1& from);
};
CHECK_SIZEOF(SLdrBurrowerMP1, 0x388);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrWarWaspMP1 final : SGOComponentProperties {
  CObjectId mProjectileWeapon;
  CObjectId mProjectileVisorParticle;
  CObjectId mProjectileVisorSfx;
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  SLdrContactDamage_MP1Typedef mContactDamage;
  SLdrContactDamage_MP1Typedef mProjectileDamage;
  int mFlavor;
  bool x384_;

  SLdrWarWaspMP1();
  SLdrWarWaspMP1(SLdrWarWaspMP1&& other) = default;
  ~SLdrWarWaspMP1() override;
  SLdrWarWaspMP1& operator=(SLdrWarWaspMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrWarWaspMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWarWaspMP1& from, SLdrWarWaspMP1& to);
  static SLdrWarWaspMP1 MakeCopy(const SLdrWarWaspMP1& from);
};
CHECK_SIZEOF(SLdrWarWaspMP1, 0x388);

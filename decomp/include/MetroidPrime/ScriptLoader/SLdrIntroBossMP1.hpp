#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrIntroBossMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  CObjectId mProjectile;
  CObjectId mBeamContactFxId;
  CObjectId mBeamPulseFxId;
  CObjectId mBeamTextureId;
  CObjectId mBeamGlowTextureId;
  SLdrContactDamage_MP1Typedef mProjectileDamage;
  CObjectId x378_;
  CObjectId x388_;
  CObjectId x398_;
  float mMinTurnAngle;

  SLdrIntroBossMP1();
  SLdrIntroBossMP1(SLdrIntroBossMP1&& other) = default;
  ~SLdrIntroBossMP1() override;
  SLdrIntroBossMP1& operator=(SLdrIntroBossMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrIntroBossMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrIntroBossMP1& from, SLdrIntroBossMP1& to);
  static SLdrIntroBossMP1 MakeCopy(const SLdrIntroBossMP1& from);
};
CHECK_SIZEOF(SLdrIntroBossMP1, 0x3b0);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrBloodFlowerMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  CObjectId mPodEffectDescId;
  CObjectId mProjectileDescId;
  CObjectId x320_;
  CObjectId x330_;
  CObjectId x340_;
  CObjectId x350_;
  CObjectId x360_;
  CObjectId mSoundId;
  SLdrContactDamage_MP1Typedef x380_;
  SLdrContactDamage_MP1Typedef mProjectileDamage;
  SLdrContactDamage_MP1Typedef mPodDamage;
  float x3f8_;

  SLdrBloodFlowerMP1();
  SLdrBloodFlowerMP1(SLdrBloodFlowerMP1&& other) = default;
  ~SLdrBloodFlowerMP1() override;
  SLdrBloodFlowerMP1& operator=(SLdrBloodFlowerMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBloodFlowerMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBloodFlowerMP1& from, SLdrBloodFlowerMP1& to);
  static SLdrBloodFlowerMP1 MakeCopy(const SLdrBloodFlowerMP1& from);
};
CHECK_SIZEOF(SLdrBloodFlowerMP1, 0x400);

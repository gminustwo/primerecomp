#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrAtomicAlphaMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  CObjectId mBombWeapon;
  CObjectId mModel;
  SLdrContactDamage_MP1Typedef mBombDamage;
  float mBombDropDelay;
  float mBombReappearDelay;
  float mBombReappearTime;
  bool mInvisible;
  bool mApplyBeamAttraction;

  SLdrAtomicAlphaMP1();
  SLdrAtomicAlphaMP1(SLdrAtomicAlphaMP1&& other) = default;
  ~SLdrAtomicAlphaMP1() override;
  SLdrAtomicAlphaMP1& operator=(SLdrAtomicAlphaMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAtomicAlphaMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAtomicAlphaMP1& from, SLdrAtomicAlphaMP1& to);
  static SLdrAtomicAlphaMP1 MakeCopy(const SLdrAtomicAlphaMP1& from);
};
CHECK_SIZEOF(SLdrAtomicAlphaMP1, 0x358);

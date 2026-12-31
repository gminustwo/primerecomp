#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrAEnergyBallMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  CObjectId x300_;
  CObjectId x310_;
  CObjectId x320_;
  CObjectId x330_;
  CObjectId x340_;
  CObjectId x350_;
  CObjectId x360_;
  SLdrContactDamage_MP1Typedef x370_;
  SLdrContactDamage_MP1Typedef x398_;
  int x3c0_;
  float x3c4_;
  float x3c8_;
  float x3cc_;
  float x3d0_;
  float x3d4_;

  SLdrAEnergyBallMP1();
  SLdrAEnergyBallMP1(SLdrAEnergyBallMP1&& other) = default;
  ~SLdrAEnergyBallMP1() override;
  SLdrAEnergyBallMP1& operator=(SLdrAEnergyBallMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAEnergyBallMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAEnergyBallMP1& from, SLdrAEnergyBallMP1& to);
  static SLdrAEnergyBallMP1 MakeCopy(const SLdrAEnergyBallMP1& from);
};
CHECK_SIZEOF(SLdrAEnergyBallMP1, 0x3d8);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlare1_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrDroneMP1 final : SGOComponentProperties {
  CObjectId x8_;
  CObjectId x18_;
  CObjectId x28_;
  CObjectId x38_;
  CObjectId x48_;
  CObjectId x58_;
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  SLdrContactDamage_MP1Typedef x360_;
  SLdrContactDamage_MP1Typedef x388_;
  SLdrFlare1_MP1Typedef x3b0_;
  SLdrFlare1_MP1Typedef x3dc_;
  SLdrFlare1_MP1Typedef x408_;
  SLdrFlare1_MP1Typedef x434_;
  SLdrFlare1_MP1Typedef x460_;
  CObjectId x48c_;
  CObjectId x49c_;
  CObjectId x4ac_;
  CObjectId x4bc_;
  CObjectId x4cc_;
  int x4dc_;
  float x4e0_;
  uint x4e4_;
  float x4e8_;
  float x4ec_;
  float x4f0_;
  float x4f4_;
  float x4f8_;
  float x4fc_;
  float x500_;
  float x504_;
  float x508_;
  float x50c_;
  float x510_;
  float x514_;
  float x518_;
  float x51c_;
  float x520_;
  float x524_;
  float x528_;
  float x52c_;
  float x530_;
  float x534_;
  float x538_;
  float x53c_;
  float x540_;
  bool x544_;

  SLdrDroneMP1();
  SLdrDroneMP1(SLdrDroneMP1&& other) = default;
  ~SLdrDroneMP1() override;
  SLdrDroneMP1& operator=(SLdrDroneMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDroneMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDroneMP1& from, SLdrDroneMP1& to);
  static SLdrDroneMP1 MakeCopy(const SLdrDroneMP1& from);
};
CHECK_SIZEOF(SLdrDroneMP1, 0x548);

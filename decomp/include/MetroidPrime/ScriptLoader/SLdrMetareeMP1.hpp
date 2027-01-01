#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"

struct SLdrMetareeMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  SLdrContactDamage_MP1Typedef mContactDamage;
  SLdrVector_MP1Typedef mOffset;
  float mDropHeight;
  float mAttackSpeed;
  float mDelay;
  float mHaltDelay;

  SLdrMetareeMP1();
  SLdrMetareeMP1(SLdrMetareeMP1&& other) = default;
  ~SLdrMetareeMP1() override;
  SLdrMetareeMP1& operator=(SLdrMetareeMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMetareeMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMetareeMP1& from, SLdrMetareeMP1& to);
  static SLdrMetareeMP1 MakeCopy(const SLdrMetareeMP1& from);
};
CHECK_SIZEOF(SLdrMetareeMP1, 0x348);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntroBossAttack_MP1Typedef.hpp"

struct SLdrAScriptBeamMP1 final : SGOComponentProperties {
  CObjectId mWeaponDescId;
  SLdrIntroBossAttack_MP1Typedef mBeamInfo;
  SLdrContactDamage_MP1Typedef mContactDamage;
  CObjectId xcc_;

  SLdrAScriptBeamMP1();
  SLdrAScriptBeamMP1(SLdrAScriptBeamMP1&& other) = default;
  ~SLdrAScriptBeamMP1() override;
  SLdrAScriptBeamMP1& operator=(SLdrAScriptBeamMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAScriptBeamMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAScriptBeamMP1& from, SLdrAScriptBeamMP1& to);
  static SLdrAScriptBeamMP1 MakeCopy(const SLdrAScriptBeamMP1& from);
};
CHECK_SIZEOF(SLdrAScriptBeamMP1, 0xe0);

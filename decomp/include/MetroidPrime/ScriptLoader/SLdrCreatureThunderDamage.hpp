#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageOverTime.hpp"
#include "MetroidPrime/ScriptLoader/SLdrElementalShotInfo.hpp"

struct SLdrCreatureThunderDamage final : SGOComponentProperties {
  SLdrElementalShotInfo mElementalShotInfo;
  SLdrDamageOverTime mDamageOverTime;
  CDataEnumValue x80_;
  float x84_;

  SLdrCreatureThunderDamage();
  SLdrCreatureThunderDamage(SLdrCreatureThunderDamage&& other) = default;
  ~SLdrCreatureThunderDamage() override;
  SLdrCreatureThunderDamage& operator=(SLdrCreatureThunderDamage&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureThunderDamage& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureThunderDamage& from, SLdrCreatureThunderDamage& to);
  static SLdrCreatureThunderDamage MakeCopy(const SLdrCreatureThunderDamage& from);
};
CHECK_SIZEOF(SLdrCreatureThunderDamage, 0x88);

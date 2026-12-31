#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageOverTime.hpp"
#include "MetroidPrime/ScriptLoader/SLdrElementalShotInfo.hpp"

struct SLdrCreatureFireDamage final : SGOComponentProperties {
  SLdrElementalShotInfo mElementalShotInfo;
  SLdrDamageOverTime mDamageOverTime;
  CDataEnumValue x80_;
  float mBurnTime;

  SLdrCreatureFireDamage();
  SLdrCreatureFireDamage(SLdrCreatureFireDamage&& other) = default;
  ~SLdrCreatureFireDamage() override;
  SLdrCreatureFireDamage& operator=(SLdrCreatureFireDamage&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureFireDamage& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureFireDamage& from, SLdrCreatureFireDamage& to);
  static SLdrCreatureFireDamage MakeCopy(const SLdrCreatureFireDamage& from);
};
CHECK_SIZEOF(SLdrCreatureFireDamage, 0x88);

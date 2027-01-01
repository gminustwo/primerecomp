#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageVulnerability.hpp"

struct SLdrCreatureArmor final : SGOComponentProperties {
  rstl::string x8_;
  SLdrDamageVulnerability mDamageVulnerability;
  int x98_;

  SLdrCreatureArmor();
  SLdrCreatureArmor(SLdrCreatureArmor&& other) = default;
  ~SLdrCreatureArmor() override;
  SLdrCreatureArmor& operator=(SLdrCreatureArmor&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureArmor& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureArmor& from, SLdrCreatureArmor& to);
  static SLdrCreatureArmor MakeCopy(const SLdrCreatureArmor& from);
};
CHECK_SIZEOF(SLdrCreatureArmor, 0xa0);

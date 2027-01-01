#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageVulnerability.hpp"
#include "MetroidPrime/ScriptLoader/SLdrElementalShotInfo.hpp"

struct SLdrCreatureIceDamage final : SGOComponentProperties {
  SLdrElementalShotInfo mElementalShotInfo;
  SLdrDamageVulnerability mDamageVulnerability;
  rstl::rc_ptr< STypedefInterfaceProperties > x90_;
  SLdrDamageInfo mDamageInfo;
  float x180_;
  float x184_;
  float x188_;
  float x18c_;

  SLdrCreatureIceDamage();
  SLdrCreatureIceDamage(SLdrCreatureIceDamage&& other) = default;
  ~SLdrCreatureIceDamage() override;
  SLdrCreatureIceDamage& operator=(SLdrCreatureIceDamage&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureIceDamage& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureIceDamage& from, SLdrCreatureIceDamage& to);
  static SLdrCreatureIceDamage MakeCopy(const SLdrCreatureIceDamage& from);
};
CHECK_SIZEOF(SLdrCreatureIceDamage, 0x190);

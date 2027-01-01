#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageVulnerability.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageVulnerabilityWithDataEnum.hpp"

struct SLdrCreatureHealth final : SGOComponentProperties {
  SLdrDamageVulnerability mDamageVulnerability;
  TSLdrVector< SLdrDamageVulnerabilityWithDataEnum > x80_;
  CColor4f xa8_;
  CColor4f xb8_;
  rstl::string xc8_;
  rstl::string xe0_;
  int xf8_;
  float xfc_;
  ELdrActionOnDeath mActionOnDeath;
  float x104_;
  float x108_;
  float x10c_;
  bool x110_;
  bool x111_;
  bool x112_;
  bool x113_;
  bool x114_;

  SLdrCreatureHealth();
  SLdrCreatureHealth(SLdrCreatureHealth&& other) = default;
  ~SLdrCreatureHealth() override;
  SLdrCreatureHealth& operator=(SLdrCreatureHealth&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureHealth& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureHealth& from, SLdrCreatureHealth& to);
  static SLdrCreatureHealth MakeCopy(const SLdrCreatureHealth& from);
};
CHECK_SIZEOF(SLdrCreatureHealth, 0x118);

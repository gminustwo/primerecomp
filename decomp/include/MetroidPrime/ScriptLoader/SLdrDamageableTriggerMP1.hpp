#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHealth_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVisor_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVulnerability_MP1Typedef.hpp"

struct SLdrDamageableTriggerMP1 final : SGOComponentProperties {
  SLdrHealth_MP1Typedef mHealth;
  SLdrVulnerability_MP1Typedef mVulnerability;
  SLdrVisor_MP1Typedef mVisor;
  float x90_;
  int x94_;
  bool mCanOrbit;
  bool x99_;
  bool x9a_;

  SLdrDamageableTriggerMP1();
  SLdrDamageableTriggerMP1(SLdrDamageableTriggerMP1&& other) = default;
  ~SLdrDamageableTriggerMP1() override;
  SLdrDamageableTriggerMP1& operator=(SLdrDamageableTriggerMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDamageableTriggerMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDamageableTriggerMP1& from, SLdrDamageableTriggerMP1& to);
  static SLdrDamageableTriggerMP1 MakeCopy(const SLdrDamageableTriggerMP1& from);
};
CHECK_SIZEOF(SLdrDamageableTriggerMP1, 0xa0);

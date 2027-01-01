#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"

struct SLdrTriggerMP1 final : SGOComponentProperties {
  SLdrVector_MP1Typedef mForceField;
  SLdrContactDamage_MP1Typedef mContactDamage;
  float x3c_;
  int mTriggerFlags;
  bool x44_;
  bool x45_;
  bool mDeactivateOnEntered;
  bool mDeactivateOnExited;

  SLdrTriggerMP1();
  SLdrTriggerMP1(SLdrTriggerMP1&& other) = default;
  ~SLdrTriggerMP1() override;
  SLdrTriggerMP1& operator=(SLdrTriggerMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTriggerMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTriggerMP1& from, SLdrTriggerMP1& to);
  static SLdrTriggerMP1 MakeCopy(const SLdrTriggerMP1& from);
};
CHECK_SIZEOF(SLdrTriggerMP1, 0x48);

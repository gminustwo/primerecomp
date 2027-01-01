#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageOverTime.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageTypeAmount.hpp"

struct SLdrDamageInfo final {
  CDataEnumValue x0_;
  CDataEnumValue x4_;
  SLdrDamageTypeAmount mDamageTypeAmount;
  rstl::rc_ptr< STypedefInterfaceProperties > x20_;
  CVector3f x30_;
  SLdrDamageOverTime mDamageOverTime;
  ELdrDamageSource mDamageSource;
  ELdrAttackPriority mAttackPriority;
  ELdrIgnoreOffscreenDamage mIgnoreOffscreenDamage;
  uint xb4_;
  ELdrRadiusDamageTest mRadiusDamageTest;
  uint xbc_;
  float xc0_;
  ELdrOverrideKnockbackCalculation mOverrideKnockbackCalculation;
  uint xc8_;
  float xcc_;
  uint xd0_;
  bool xd4_;
  bool xd5_;
  bool xd6_;
  bool xd7_;
  bool xd8_;

  SLdrDamageInfo();
  SLdrDamageInfo(SLdrDamageInfo&& other) = default;
  ~SLdrDamageInfo();
  SLdrDamageInfo& operator=(SLdrDamageInfo&& other) = default;

  static void Load(SLdrDamageInfo& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDamageInfo& from, SLdrDamageInfo& to);
  static SLdrDamageInfo MakeCopy(const SLdrDamageInfo& from);
};
CHECK_SIZEOF(SLdrDamageInfo, 0xe0);

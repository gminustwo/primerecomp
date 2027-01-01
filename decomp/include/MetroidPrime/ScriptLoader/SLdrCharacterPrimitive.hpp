#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionBehaviors.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionFilters.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonTouchData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageVulnerability.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRuleSetData.hpp"

struct SLdrCharacterPrimitive final {
  rstl::string x0_;
  SLdrCommonTouchData mCommonTouchData;
  SLdrRuleSetData mRuleSetData;
  rstl::string x110_;
  SLdrCollisionFilters x128_;
  SLdrCollisionFilters x13e_;
  SLdrCollisionFilters x154_;
  SLdrCollisionBehaviors x16a_;
  SLdrCollisionBehaviors x178_;
  TSLdrVector< SLdrDamageInfo > x188_;
  TSLdrVector< SLdrDamageVulnerability > x1b0_;
  int x1d8_;
  ELdrIgnoreListMode mIgnoreListMode;
  float mIgnoreOtherEntityTime;
  float x1e4_;
  float x1e8_;
  ELdrMaterialTypeEnum mMaterialTypeEnum;
  bool x1f0_;
  bool x1f1_;
  bool x1f2_;
  bool x1f3_;
  bool x1f4_;
  bool x1f5_;
  bool x1f6_;
  bool x1f7_;

  SLdrCharacterPrimitive();
  SLdrCharacterPrimitive(SLdrCharacterPrimitive&& other) = default;
  ~SLdrCharacterPrimitive();
  SLdrCharacterPrimitive& operator=(SLdrCharacterPrimitive&& other) = default;

  static void Load(SLdrCharacterPrimitive& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCharacterPrimitive& from, SLdrCharacterPrimitive& to);
  static SLdrCharacterPrimitive MakeCopy(const SLdrCharacterPrimitive& from);
};
CHECK_SIZEOF(SLdrCharacterPrimitive, 0x1f8);

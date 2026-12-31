#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrElementalShotInfo final {
  float x0_;
  ELdrDamageType mDamageType;
  int x8_;

  SLdrElementalShotInfo();
  SLdrElementalShotInfo(SLdrElementalShotInfo&& other) = default;
  ~SLdrElementalShotInfo();
  SLdrElementalShotInfo& operator=(SLdrElementalShotInfo&& other) = default;

  static void Load(SLdrElementalShotInfo& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrElementalShotInfo& from, SLdrElementalShotInfo& to);
  static SLdrElementalShotInfo MakeCopy(const SLdrElementalShotInfo& from);
};
CHECK_SIZEOF(SLdrElementalShotInfo, 0xc);

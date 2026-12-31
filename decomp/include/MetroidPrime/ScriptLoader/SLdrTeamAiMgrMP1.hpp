#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTeamAiMgrMP1 final : SGOComponentProperties {
  int mAiCount;
  int mMeleeCount;
  int mProjectileCount;
  int mUnknownCount;
  int mMaxMeleeAttackerCount;
  int mMaxProjectileAttackerCount;
  int mPositionMode;
  float mMeleeTimeInterval;
  float mProjectileTimeInterval;

  SLdrTeamAiMgrMP1();
  SLdrTeamAiMgrMP1(SLdrTeamAiMgrMP1&& other) = default;
  ~SLdrTeamAiMgrMP1() override;
  SLdrTeamAiMgrMP1& operator=(SLdrTeamAiMgrMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTeamAiMgrMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTeamAiMgrMP1& from, SLdrTeamAiMgrMP1& to);
  static SLdrTeamAiMgrMP1 MakeCopy(const SLdrTeamAiMgrMP1& from);
};
CHECK_SIZEOF(SLdrTeamAiMgrMP1, 0x30);

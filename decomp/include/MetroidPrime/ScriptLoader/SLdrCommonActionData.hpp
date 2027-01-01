#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

struct SLdrCommonActionData final {
  CDataEnumValue mAction;
  CDataEnumValue mTokenType;
  TSLdrVector< rstl::rc_ptr< SLdrICreatureCondition > > mSelectConditions;
  TSLdrVector< rstl::rc_ptr< SLdrICreatureCondition > > mUseConditions;
  TSLdrVector< rstl::rc_ptr< SLdrICreatureCondition > > mCancelConditions;
  ELdrTeamAIAction mTeamAIAction;
  float mCooldown;
  int mMaxUses;
  float mIdealDistance;
  float mHeight;
  int mPriority;
  float mAttemptTimeout;
  bool mEnabled;
  bool x9d_;
  bool x9e_;
  bool x9f_;

  SLdrCommonActionData();
  SLdrCommonActionData(SLdrCommonActionData&& other) = default;
  ~SLdrCommonActionData();
  SLdrCommonActionData& operator=(SLdrCommonActionData&& other) = default;

  static void Load(SLdrCommonActionData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCommonActionData& from, SLdrCommonActionData& to);
  static SLdrCommonActionData MakeCopy(const SLdrCommonActionData& from);
};
CHECK_SIZEOF(SLdrCommonActionData, 0xa0);

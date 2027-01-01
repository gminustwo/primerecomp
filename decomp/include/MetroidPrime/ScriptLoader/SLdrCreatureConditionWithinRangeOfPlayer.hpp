#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionWithinRangeOfPlayer;

struct SLdrCreatureConditionWithinRangeOfPlayer final : SLdrICreatureCondition {
  float mMinRange;
  float mMaxRange;
  float mPredictionTime;
  bool mPredictPlayer;
  bool mIgnoreHeight;

  SLdrCreatureConditionWithinRangeOfPlayer();
  SLdrCreatureConditionWithinRangeOfPlayer(SLdrCreatureConditionWithinRangeOfPlayer&& other) = default;
  ~SLdrCreatureConditionWithinRangeOfPlayer() override;
  SLdrCreatureConditionWithinRangeOfPlayer& operator=(SLdrCreatureConditionWithinRangeOfPlayer&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionWithinRangeOfPlayer > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionWithinRangeOfPlayer >& self) const;

  static void Load(SLdrCreatureConditionWithinRangeOfPlayer& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionWithinRangeOfPlayer& from, SLdrCreatureConditionWithinRangeOfPlayer& to);
  static SLdrCreatureConditionWithinRangeOfPlayer MakeCopy(const SLdrCreatureConditionWithinRangeOfPlayer& from);
};
CHECK_SIZEOF(SLdrCreatureConditionWithinRangeOfPlayer, 0x18);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionWithinRange;

struct SLdrCreatureConditionWithinRange final : SLdrICreatureCondition {
  float mMinRange;
  float mMaxRange;
  float mPredictionTime;
  bool mPredictPlayer;
  bool mIgnoreHeight;

  SLdrCreatureConditionWithinRange();
  SLdrCreatureConditionWithinRange(SLdrCreatureConditionWithinRange&& other) = default;
  ~SLdrCreatureConditionWithinRange() override;
  SLdrCreatureConditionWithinRange& operator=(SLdrCreatureConditionWithinRange&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionWithinRange > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionWithinRange >& self) const;

  static void Load(SLdrCreatureConditionWithinRange& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionWithinRange& from, SLdrCreatureConditionWithinRange& to);
  static SLdrCreatureConditionWithinRange MakeCopy(const SLdrCreatureConditionWithinRange& from);
};
CHECK_SIZEOF(SLdrCreatureConditionWithinRange, 0x18);

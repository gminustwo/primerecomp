#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScriptCondition.hpp"

class CScriptConditionWithinRange;

struct SLdrScriptConditionWithinRange final : SLdrIScriptCondition {
  float mMinDistance;
  float mMaxDistance;
  float mPredictionTime;
  bool mIgnoreHeight;
  bool mPredictPosition;

  SLdrScriptConditionWithinRange();
  SLdrScriptConditionWithinRange(SLdrScriptConditionWithinRange&& other) = default;
  ~SLdrScriptConditionWithinRange() override;
  SLdrScriptConditionWithinRange& operator=(SLdrScriptConditionWithinRange&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IScriptCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrIScriptCondition >& self) const override;
  rstl::auto_ptr< CScriptConditionWithinRange > BuildTypedef(const rstl::rc_ptr< SLdrScriptConditionWithinRange >& self) const;

  static void Load(SLdrScriptConditionWithinRange& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptConditionWithinRange& from, SLdrScriptConditionWithinRange& to);
  static SLdrScriptConditionWithinRange MakeCopy(const SLdrScriptConditionWithinRange& from);
};
CHECK_SIZEOF(SLdrScriptConditionWithinRange, 0x18);
